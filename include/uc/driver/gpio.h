#ifndef UC_DRIVER_GPIO_H
#define UC_DRIVER_GPIO_H

#include <uc/driver/device.h>
#include <uc/sys/errno.h>
#include <uc/sys/types.h>

typedef enum {
    UC_GPIO_DIR_INPUT = 0,
    UC_GPIO_DIR_OUTPUT,
    UC_GPIO_DIR_OUTPUT_OD,
} uc_gpio_dir_t;

typedef enum {
    UC_GPIO_PULL_NONE = 0,
    UC_GPIO_PULL_UP,
    UC_GPIO_PULL_DOWN,
} uc_gpio_pull_t;

typedef enum {
    UC_GPIO_IRQ_NONE = 0,
    UC_GPIO_IRQ_RISING,
    UC_GPIO_IRQ_FALLING,
    UC_GPIO_IRQ_BOTH,
    UC_GPIO_IRQ_LOW,
    UC_GPIO_IRQ_HIGH,
} uc_gpio_irq_trig_t;

struct uc_gpio_config {
    uc_gpio_dir_t  dir;
    uc_gpio_pull_t pull;
    bool           initial_high;
};

typedef void (*uc_gpio_irq_cb_t)(uint32_t pin, void *arg);

struct uc_gpio_ops {
    int (*configure)(struct uc_device *dev, uint32_t pin,
                     const struct uc_gpio_config *cfg);
    int (*write)(struct uc_device *dev, uint32_t pin, bool high);
    int (*read)(struct uc_device *dev, uint32_t pin);
    int (*toggle)(struct uc_device *dev, uint32_t pin);
    int (*irq_attach)(struct uc_device *dev, uint32_t pin,
                      uc_gpio_irq_trig_t trig, uc_gpio_irq_cb_t cb, void *arg);
    int (*irq_enable)(struct uc_device *dev, uint32_t pin, bool enable);
};

static inline int uc_gpio_configure(struct uc_device *dev, uint32_t pin,
                                    const struct uc_gpio_config *cfg)
{
    if (dev == NULL || dev->ops == NULL || cfg == NULL) {
        return -UC_EINVAL;
    }
    const struct uc_gpio_ops *ops = (const struct uc_gpio_ops *)dev->ops;
    return ops->configure ? ops->configure(dev, pin, cfg) : -UC_ENOSYS;
}

static inline int uc_gpio_write(struct uc_device *dev, uint32_t pin, bool high)
{
    if (dev == NULL || dev->ops == NULL) {
        return -UC_EINVAL;
    }
    const struct uc_gpio_ops *ops = (const struct uc_gpio_ops *)dev->ops;
    return ops->write ? ops->write(dev, pin, high) : -UC_ENOSYS;
}

static inline int uc_gpio_read(struct uc_device *dev, uint32_t pin)
{
    if (dev == NULL || dev->ops == NULL) {
        return -UC_EINVAL;
    }
    const struct uc_gpio_ops *ops = (const struct uc_gpio_ops *)dev->ops;
    return ops->read ? ops->read(dev, pin) : -UC_ENOSYS;
}

static inline int uc_gpio_toggle(struct uc_device *dev, uint32_t pin)
{
    if (dev == NULL || dev->ops == NULL) {
        return -UC_EINVAL;
    }
    const struct uc_gpio_ops *ops = (const struct uc_gpio_ops *)dev->ops;
    return ops->toggle ? ops->toggle(dev, pin) : -UC_ENOSYS;
}

static inline int uc_gpio_irq_attach(struct uc_device *dev, uint32_t pin,
                                     uc_gpio_irq_trig_t trig,
                                     uc_gpio_irq_cb_t cb, void *arg)
{
    if (dev == NULL || dev->ops == NULL) {
        return -UC_EINVAL;
    }
    const struct uc_gpio_ops *ops = (const struct uc_gpio_ops *)dev->ops;
    return ops->irq_attach ? ops->irq_attach(dev, pin, trig, cb, arg) : -UC_ENOSYS;
}

static inline int uc_gpio_irq_enable(struct uc_device *dev, uint32_t pin, bool enable)
{
    if (dev == NULL || dev->ops == NULL) {
        return -UC_EINVAL;
    }
    const struct uc_gpio_ops *ops = (const struct uc_gpio_ops *)dev->ops;
    return ops->irq_enable ? ops->irq_enable(dev, pin, enable) : -UC_ENOSYS;
}

#endif /* UC_DRIVER_GPIO_H */
