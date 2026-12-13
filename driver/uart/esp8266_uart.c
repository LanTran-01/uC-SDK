#include "esp8266_uart.h"

#include <uc/arch/barrier.h>
#include <uc/driver/uart.h>
#include <uc/sys/errno.h>
#include <uc/sys/types.h>

#include "esp8266_iomux_regs.h"
#include "esp8266_soc.h"
#include "esp8266_uart_regs.h"

struct esp8266_uart_hw_cfg {
    uint32_t uart_id;
    bool     has_rx;
};

static const struct esp8266_uart_hw_cfg s_uart0_cfg = {
    .uart_id = 0U,
    .has_rx  = true,
};

static const struct esp8266_uart_hw_cfg s_uart1_cfg = {
    .uart_id = 1U,
    .has_rx  = false, /* UART1 RX shares SPI flash pins on ESP8266 */
};

static void esp8266_uart_config_pins(uint32_t id)
{
    if (id == 0U) {
        /* UART0 TX on GPIO1 (U0TXD), RX on GPIO3 (U0RXD with pull-up) */
        uint32_t tx = esp8266_reg_read(ESP8266_IOMUX_U0TXD);
        tx &= ~ESP8266_IOMUX_FUNC_MASK;
        tx |= ESP8266_IOMUX_FUNC(ESP8266_FUNC_U0TXD);
        esp8266_reg_write(ESP8266_IOMUX_U0TXD, tx);

        uint32_t rx = esp8266_reg_read(ESP8266_IOMUX_U0RXD);
        rx &= ~ESP8266_IOMUX_FUNC_MASK;
        rx |= ESP8266_IOMUX_FUNC(ESP8266_FUNC_U0RXD) | ESP8266_IOMUX_PULLUP;
        esp8266_reg_write(ESP8266_IOMUX_U0RXD, rx);
    } else {
        /* UART1 TX-only on GPIO2 (U1TXD) */
        uint32_t tx = esp8266_reg_read(ESP8266_IOMUX_GPIO2);
        tx &= ~ESP8266_IOMUX_FUNC_MASK;
        tx |= ESP8266_IOMUX_FUNC(ESP8266_FUNC_U1TXD);
        esp8266_reg_write(ESP8266_IOMUX_GPIO2, tx);
    }
}

static uint32_t esp8266_uart_tx_fifo_count(uint32_t id)
{
    return (esp8266_reg_read(ESP8266_UART_STATUS(id)) & ESP8266_UART_TXFIFO_CNT_MASK)
           >> ESP8266_UART_TXFIFO_CNT_SHIFT;
}

static uint32_t esp8266_uart_rx_fifo_count(uint32_t id)
{
    return esp8266_reg_read(ESP8266_UART_STATUS(id)) & ESP8266_UART_RXFIFO_CNT_MASK;
}

static int esp8266_uart_hw_init(struct uc_device *dev,
                                const struct uc_uart_config *cfg)
{
    if (dev == NULL || dev->cfg == NULL || cfg == NULL) {
        return -UC_EINVAL;
    }
    if (cfg->baudrate == 0U || cfg->data_bits < 5U || cfg->data_bits > 8U ||
        (cfg->stop_bits != 1U && cfg->stop_bits != 2U)) {
        return -UC_EINVAL;
    }

    const struct esp8266_uart_hw_cfg *hw =
        (const struct esp8266_uart_hw_cfg *)dev->cfg;
    uint32_t id = hw->uart_id;

    esp8266_uart_config_pins(id);

    /* Disable and clear all UART interrupts (polling mode baseline) */
    esp8266_reg_write(ESP8266_UART_INT_ENA(id), 0U);
    esp8266_reg_write(ESP8266_UART_INT_CLR(id), 0xFFFFFFFFUL);

    /* Configure baudrate divider from 80 MHz APB clock (rounded) */
    uint32_t div = (ESP8266_APB_CLK_HZ + (cfg->baudrate / 2U)) / cfg->baudrate;
    esp8266_reg_write(ESP8266_UART_CLKDIV(id), div & 0x000FFFFFUL);

    /* Configure frame format (data bits, stop bits, parity) */
    uint32_t conf0 = 0U;
    conf0 |= ((uint32_t)(cfg->data_bits - 5U) << ESP8266_UART_CONF0_BITS_SHIFT);
    conf0 |= ((cfg->stop_bits == 2U ? 3UL : 1UL) << ESP8266_UART_CONF0_STOP_SHIFT);

    if (cfg->parity == UC_UART_PARITY_EVEN) {
        conf0 |= ESP8266_UART_CONF0_PARITY_EN;
    } else if (cfg->parity == UC_UART_PARITY_ODD) {
        conf0 |= ESP8266_UART_CONF0_PARITY_EN | ESP8266_UART_CONF0_PARITY;
    }

    /* Pulse TX/RX FIFO reset bits to drop stale ROM boot bytes */
    esp8266_reg_write(ESP8266_UART_CONF0(id),
                      conf0 | ESP8266_UART_CONF0_TXFIFO_RST | ESP8266_UART_CONF0_RXFIFO_RST);
    uc_arch_mem_barrier();
    esp8266_reg_write(ESP8266_UART_CONF0(id), conf0);
    uc_arch_mem_barrier();

    dev->initialized = true;
    return UC_OK;
}

static int esp8266_uart_hw_deinit(struct uc_device *dev)
{
    if (dev == NULL || dev->cfg == NULL) {
        return -UC_EINVAL;
    }
    const struct esp8266_uart_hw_cfg *hw =
        (const struct esp8266_uart_hw_cfg *)dev->cfg;

    esp8266_reg_write(ESP8266_UART_INT_ENA(hw->uart_id), 0U);
    esp8266_reg_write(ESP8266_UART_INT_CLR(hw->uart_id), 0xFFFFFFFFUL);
    dev->initialized = false;
    return UC_OK;
}

static int esp8266_uart_hw_putc(struct uc_device *dev, uint8_t ch)
{
    if (dev == NULL || dev->cfg == NULL) {
        return -UC_EINVAL;
    }
    const struct esp8266_uart_hw_cfg *hw =
        (const struct esp8266_uart_hw_cfg *)dev->cfg;
    uint32_t id = hw->uart_id;

    while (esp8266_uart_tx_fifo_count(id) >= (ESP8266_UART_FIFO_LEN - 2U)) {
        /* Wait for space in 128-byte TX hardware FIFO */
    }

    esp8266_reg_write(ESP8266_UART_FIFO(id), (uint32_t)ch);
    return UC_OK;
}

static int esp8266_uart_hw_getc(struct uc_device *dev, uint8_t *out_ch)
{
    if (dev == NULL || dev->cfg == NULL || out_ch == NULL) {
        return -UC_EINVAL;
    }
    const struct esp8266_uart_hw_cfg *hw =
        (const struct esp8266_uart_hw_cfg *)dev->cfg;
    if (!hw->has_rx) {
        return -UC_ENOSYS;
    }

    uint32_t id = hw->uart_id;
    if (esp8266_uart_rx_fifo_count(id) == 0U) {
        return -UC_EAGAIN;
    }

    *out_ch = (uint8_t)(esp8266_reg_read(ESP8266_UART_FIFO(id)) & 0xFFU);
    return UC_OK;
}

static int esp8266_uart_hw_flush(struct uc_device *dev)
{
    if (dev == NULL || dev->cfg == NULL) {
        return -UC_EINVAL;
    }
    const struct esp8266_uart_hw_cfg *hw =
        (const struct esp8266_uart_hw_cfg *)dev->cfg;
    uint32_t id = hw->uart_id;

    while (esp8266_uart_tx_fifo_count(id) != 0U) {
        /* Wait until TX FIFO drains */
    }
    return UC_OK;
}

static const struct uc_uart_ops s_esp8266_uart_ops = {
    .init   = esp8266_uart_hw_init,
    .deinit = esp8266_uart_hw_deinit,
    .putc   = esp8266_uart_hw_putc,
    .getc   = esp8266_uart_hw_getc,
    .flush  = esp8266_uart_hw_flush,
};

static struct uc_device s_esp8266_uart0_dev = {
    .name        = "uart0",
    .ops         = &s_esp8266_uart_ops,
    .cfg         = &s_uart0_cfg,
    .priv        = NULL,
    .initialized = false,
};

static struct uc_device s_esp8266_uart1_dev = {
    .name        = "uart1",
    .ops         = &s_esp8266_uart_ops,
    .cfg         = &s_uart1_cfg,
    .priv        = NULL,
    .initialized = false,
};

struct uc_device *esp8266_uart_device(uint32_t uart_id)
{
    if (uart_id == 0U) {
        return &s_esp8266_uart0_dev;
    }
    if (uart_id == 1U) {
        return &s_esp8266_uart1_dev;
    }
    return NULL;
}

int esp8266_uart_driver_init(void)
{
    int rc = uc_device_register(&s_esp8266_uart0_dev);
    if (rc != UC_OK && rc != -UC_EBUSY) {
        return rc;
    }

    rc = uc_device_register(&s_esp8266_uart1_dev);
    if (rc != UC_OK && rc != -UC_EBUSY) {
        return rc;
    }

    return UC_OK;
}
