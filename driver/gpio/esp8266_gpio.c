#include "esp8266_gpio.h"

#include <uc/arch/barrier.h>
#include <uc/arch/irq.h>
#include <uc/arch/sections.h>
#include <uc/driver/gpio.h>
#include <uc/sys/errno.h>
#include <uc/sys/types.h>

#include "esp8266_gpio_regs.h"
#include "esp8266_iomux_regs.h"
#include "esp8266_soc.h"

#define ESP8266_GPIO_STD_COUNT 16U /* GPIO0..15 */
#define ESP8266_GPIO_PIN_RTC16 16U /* RTC-domain GPIO16 */

struct esp8266_pin_mux_info {
    uintptr_t iomux_reg;
    uint8_t   gpio_func;
};

static const struct esp8266_pin_mux_info s_pin_mux[ESP8266_GPIO_STD_COUNT] = {
    [0]  = { ESP8266_IOMUX_GPIO0,    ESP8266_FUNC_GPIO0  },
    [1]  = { ESP8266_IOMUX_U0TXD,    ESP8266_FUNC_GPIO1  },
    [2]  = { ESP8266_IOMUX_GPIO2,    ESP8266_FUNC_GPIO2  },
    [3]  = { ESP8266_IOMUX_U0RXD,    ESP8266_FUNC_GPIO3  },
    [4]  = { ESP8266_IOMUX_GPIO4,    ESP8266_FUNC_GPIO4  },
    [5]  = { ESP8266_IOMUX_GPIO5,    ESP8266_FUNC_GPIO5  },
    [6]  = { ESP8266_IOMUX_SD_CLK,   3U                  },
    [7]  = { ESP8266_IOMUX_SD_DATA0, 3U                  },
    [8]  = { ESP8266_IOMUX_SD_DATA1, 3U                  },
    [9]  = { ESP8266_IOMUX_SD_DATA2, 3U                  },
    [10] = { ESP8266_IOMUX_SD_DATA3, 3U                  },
    [11] = { ESP8266_IOMUX_SD_CMD,   3U                  },
    [12] = { ESP8266_IOMUX_MTDI,     ESP8266_FUNC_GPIO12 },
    [13] = { ESP8266_IOMUX_MTCK,     ESP8266_FUNC_GPIO13 },
    [14] = { ESP8266_IOMUX_MTMS,     ESP8266_FUNC_GPIO14 },
    [15] = { ESP8266_IOMUX_MTDO,     ESP8266_FUNC_GPIO15 },
};

struct esp8266_gpio_irq_slot {
    uc_gpio_irq_cb_t cb;
    void            *arg;
    uint8_t          hw_trig;
};

static struct esp8266_gpio_irq_slot s_gpio_irqs[ESP8266_GPIO_STD_COUNT];

static uint8_t esp8266_map_irq_trig(uc_gpio_irq_trig_t trig)
{
    switch (trig) {
    case UC_GPIO_IRQ_RISING:  return ESP8266_GPIO_INT_POSEDGE;
    case UC_GPIO_IRQ_FALLING: return ESP8266_GPIO_INT_NEGEDGE;
    case UC_GPIO_IRQ_BOTH:    return ESP8266_GPIO_INT_ANYEDGE;
    case UC_GPIO_IRQ_LOW:     return ESP8266_GPIO_INT_LOW_LEVEL;
    case UC_GPIO_IRQ_HIGH:    return ESP8266_GPIO_INT_HIGH_LEVEL;
    case UC_GPIO_IRQ_NONE:
    default:                  return ESP8266_GPIO_INT_DISABLE;
    }
}

static int esp8266_gpio16_configure(const struct uc_gpio_config *cfg)
{
    /* GPIO16 lives in RTC domain: no pull-up and no open-drain hardware mode */
    if (cfg->pull == UC_GPIO_PULL_UP || cfg->dir == UC_GPIO_DIR_OUTPUT_OD) {
        return -UC_EINVAL;
    }

    /* Route XPD_DCDC pad to RTC GPIO16 */
    uint32_t pad = esp8266_reg_read(ESP8266_PAD_XPD_DCDC_CONF);
    pad = (pad & 0xFFFFFFBCUL) | 0x00000001UL;
    if (cfg->pull == UC_GPIO_PULL_DOWN) {
        pad |= UC_BIT(3);
    } else {
        pad &= ~UC_BIT(3);
    }
    esp8266_reg_write(ESP8266_PAD_XPD_DCDC_CONF, pad);

    /* Select software GPIO control in RTC_GPIO_CONF */
    esp8266_reg_clear_bits(ESP8266_RTC_GPIO_CONF, 0x1UL);

    if (cfg->dir == UC_GPIO_DIR_OUTPUT) {
        if (cfg->initial_high) {
            esp8266_reg_set_bits(ESP8266_RTC_GPIO_OUT, 0x1UL);
        } else {
            esp8266_reg_clear_bits(ESP8266_RTC_GPIO_OUT, 0x1UL);
        }
        esp8266_reg_set_bits(ESP8266_RTC_GPIO_ENABLE, 0x1UL);
    } else {
        esp8266_reg_clear_bits(ESP8266_RTC_GPIO_ENABLE, 0x1UL);
    }

    uc_arch_mem_barrier();
    return UC_OK;
}

static int esp8266_gpio_configure(struct uc_device *dev, uint32_t pin,
                                  const struct uc_gpio_config *cfg)
{
    (void)dev;
    if (cfg == NULL) {
        return -UC_EINVAL;
    }

    if (pin == ESP8266_GPIO_PIN_RTC16) {
        return esp8266_gpio16_configure(cfg);
    }
    if (pin >= ESP8266_GPIO_STD_COUNT) {
        return -UC_EINVAL;
    }
    /* Standard ESP8266 GPIO0..15 pads do not have internal pull-down resistors */
    if (cfg->pull == UC_GPIO_PULL_DOWN) {
        return -UC_EINVAL;
    }

    uc_irq_key_t key = uc_arch_irq_lock();

    /* Configure IOMUX function select & pull-up */
    uintptr_t mux_reg = s_pin_mux[pin].iomux_reg;
    uint32_t mux_val = esp8266_reg_read(mux_reg);
    mux_val &= ~(ESP8266_IOMUX_FUNC_MASK | ESP8266_IOMUX_PULLUP | ESP8266_IOMUX_PULLDOWN);
    mux_val |= ESP8266_IOMUX_FUNC(s_pin_mux[pin].gpio_func);
    if (cfg->pull == UC_GPIO_PULL_UP) {
        mux_val |= ESP8266_IOMUX_PULLUP;
    }
    esp8266_reg_write(mux_reg, mux_val);

    /* Configure drive mode (push-pull vs open-drain) */
    uint32_t pin_reg = esp8266_reg_read(ESP8266_GPIO_PIN(pin));
    if (cfg->dir == UC_GPIO_DIR_OUTPUT_OD) {
        pin_reg |= ESP8266_GPIO_PIN_DRIVER_OPEN_DRAIN;
    } else {
        pin_reg &= ~ESP8266_GPIO_PIN_DRIVER_OPEN_DRAIN;
    }
    esp8266_reg_write(ESP8266_GPIO_PIN(pin), pin_reg);

    uint32_t mask = (1UL << pin);
    if (cfg->dir == UC_GPIO_DIR_INPUT) {
        esp8266_reg_write(ESP8266_GPIO_ENABLE_W1TC, mask);
    } else {
        if (cfg->initial_high) {
            esp8266_reg_write(ESP8266_GPIO_OUT_W1TS, mask);
        } else {
            esp8266_reg_write(ESP8266_GPIO_OUT_W1TC, mask);
        }
        esp8266_reg_write(ESP8266_GPIO_ENABLE_W1TS, mask);
    }

    uc_arch_mem_barrier();
    uc_arch_irq_unlock(key);
    return UC_OK;
}

static UC_IRAM_TEXT int esp8266_gpio_write(struct uc_device *dev, uint32_t pin,
                                           bool high)
{
    (void)dev;
    if (pin == ESP8266_GPIO_PIN_RTC16) {
        if (high) {
            esp8266_reg_set_bits(ESP8266_RTC_GPIO_OUT, 0x1UL);
        } else {
            esp8266_reg_clear_bits(ESP8266_RTC_GPIO_OUT, 0x1UL);
        }
        return UC_OK;
    }
    if (pin >= ESP8266_GPIO_STD_COUNT) {
        return -UC_EINVAL;
    }

    uint32_t mask = (1UL << pin);
    if (high) {
        esp8266_reg_write(ESP8266_GPIO_OUT_W1TS, mask);
    } else {
        esp8266_reg_write(ESP8266_GPIO_OUT_W1TC, mask);
    }
    return UC_OK;
}

static UC_IRAM_TEXT int esp8266_gpio_read(struct uc_device *dev, uint32_t pin)
{
    (void)dev;
    if (pin == ESP8266_GPIO_PIN_RTC16) {
        return (int)(esp8266_reg_read(ESP8266_RTC_GPIO_IN) & 0x1UL);
    }
    if (pin >= ESP8266_GPIO_STD_COUNT) {
        return -UC_EINVAL;
    }

    return (int)((esp8266_reg_read(ESP8266_GPIO_IN) >> pin) & 0x1UL);
}

static UC_IRAM_TEXT int esp8266_gpio_toggle(struct uc_device *dev, uint32_t pin)
{
    (void)dev;
    if (pin == ESP8266_GPIO_PIN_RTC16) {
        uint32_t cur = esp8266_reg_read(ESP8266_RTC_GPIO_OUT) & 0x1UL;
        return esp8266_gpio_write(dev, pin, cur == 0U);
    }
    if (pin >= ESP8266_GPIO_STD_COUNT) {
        return -UC_EINVAL;
    }

    uint32_t mask = (1UL << pin);
    if ((esp8266_reg_read(ESP8266_GPIO_OUT) & mask) != 0U) {
        esp8266_reg_write(ESP8266_GPIO_OUT_W1TC, mask);
    } else {
        esp8266_reg_write(ESP8266_GPIO_OUT_W1TS, mask);
    }
    return UC_OK;
}

static int esp8266_gpio_irq_attach(struct uc_device *dev, uint32_t pin,
                                   uc_gpio_irq_trig_t trig,
                                   uc_gpio_irq_cb_t cb, void *arg)
{
    (void)dev;
    if (pin == ESP8266_GPIO_PIN_RTC16) {
        return -UC_ENOSYS;
    }
    if (pin >= ESP8266_GPIO_STD_COUNT) {
        return -UC_EINVAL;
    }

    uc_irq_key_t key = uc_arch_irq_lock();
    s_gpio_irqs[pin].cb = cb;
    s_gpio_irqs[pin].arg = arg;
    s_gpio_irqs[pin].hw_trig = esp8266_map_irq_trig(trig);
    uc_arch_irq_unlock(key);
    return UC_OK;
}

static int esp8266_gpio_irq_enable(struct uc_device *dev, uint32_t pin,
                                   bool enable)
{
    (void)dev;
    if (pin == ESP8266_GPIO_PIN_RTC16) {
        return -UC_ENOSYS;
    }
    if (pin >= ESP8266_GPIO_STD_COUNT) {
        return -UC_EINVAL;
    }

    uc_irq_key_t key = uc_arch_irq_lock();
    uint32_t pin_reg = esp8266_reg_read(ESP8266_GPIO_PIN(pin));
    pin_reg &= ~ESP8266_GPIO_PIN_INT_TYPE_MASK;
    if (enable) {
        esp8266_reg_write(ESP8266_GPIO_STATUS_W1TC, (1UL << pin));
        pin_reg |= ((uint32_t)s_gpio_irqs[pin].hw_trig << ESP8266_GPIO_PIN_INT_TYPE_SHIFT);
    }
    esp8266_reg_write(ESP8266_GPIO_PIN(pin), pin_reg);
    uc_arch_irq_unlock(key);
    return UC_OK;
}

static UC_IRAM_TEXT void esp8266_gpio_isr(uint32_t irq, void *arg)
{
    (void)irq;
    (void)arg;

    uint32_t status = esp8266_reg_read(ESP8266_GPIO_STATUS);
    esp8266_reg_write(ESP8266_GPIO_STATUS_W1TC, status);

    for (uint32_t pin = 0U; status != 0U && pin < ESP8266_GPIO_STD_COUNT; ++pin) {
        uint32_t mask = (1UL << pin);
        if ((status & mask) == 0U) {
            continue;
        }
        status &= ~mask;

        uc_gpio_irq_cb_t cb = s_gpio_irqs[pin].cb;
        if (cb != NULL) {
            cb(pin, s_gpio_irqs[pin].arg);
        }
    }
}

static const struct uc_gpio_ops s_esp8266_gpio_ops = {
    .configure  = esp8266_gpio_configure,
    .write      = esp8266_gpio_write,
    .read       = esp8266_gpio_read,
    .toggle     = esp8266_gpio_toggle,
    .irq_attach = esp8266_gpio_irq_attach,
    .irq_enable = esp8266_gpio_irq_enable,
};

static struct uc_device s_esp8266_gpio_dev = {
    .name        = "gpio0",
    .ops         = &s_esp8266_gpio_ops,
    .cfg         = NULL,
    .priv        = s_gpio_irqs,
    .initialized = false,
};

struct uc_device *esp8266_gpio_device(void)
{
    return &s_esp8266_gpio_dev;
}

int esp8266_gpio_driver_init(void)
{
    if (s_esp8266_gpio_dev.initialized) {
        return UC_OK;
    }

    /* Clear any latched pin interrupt flags and bind CPU GPIO IRQ line */
    esp8266_reg_write(ESP8266_GPIO_STATUS_W1TC, 0xFFFFUL);

    int rc = uc_arch_irq_register(ESP8266_IRQ_GPIO, esp8266_gpio_isr, NULL);
    if (rc != UC_OK) {
        return rc;
    }
    uc_arch_irq_enable(ESP8266_IRQ_GPIO);

    rc = uc_device_register(&s_esp8266_gpio_dev);
    if (rc != UC_OK && rc != -UC_EBUSY) {
        return rc;
    }

    s_esp8266_gpio_dev.initialized = true;
    return UC_OK;
}
