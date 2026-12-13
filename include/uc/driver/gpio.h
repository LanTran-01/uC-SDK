/**
 * @file    gpio.h
 * @brief   Portable General-Purpose Input/Output (GPIO) driver API.
 * @details Declares the hardware-independent GPIO types, operations table, and
 *          inline dispatch wrappers implemented by SoC drivers in `driver/gpio/`.
 */

#ifndef UC_DRIVER_GPIO_H
#define UC_DRIVER_GPIO_H

#include <uc/driver/device.h>
#include <uc/sys/errno.h>
#include <uc/sys/types.h>

/** @brief Logical pin direction and output drive mode. */
typedef enum {
    UC_GPIO_DIR_INPUT = 0,  /**< High-impedance digital input. */
    UC_GPIO_DIR_OUTPUT,     /**< Push-pull digital output. */
    UC_GPIO_DIR_OUTPUT_OD,  /**< Open-drain digital output. */
} uc_gpio_dir_t;

/** @brief Internal pad pull-resistor configuration. */
typedef enum {
    UC_GPIO_PULL_NONE = 0,  /**< Floating (no internal pull). */
    UC_GPIO_PULL_UP,        /**< Internal pull-up enabled. */
    UC_GPIO_PULL_DOWN,      /**< Internal pull-down enabled (where supported). */
} uc_gpio_pull_t;

/** @brief Hardware edge/level interrupt trigger mode. */
typedef enum {
    UC_GPIO_IRQ_NONE = 0,   /**< Interrupt disabled. */
    UC_GPIO_IRQ_RISING,     /**< Rising edge trigger. */
    UC_GPIO_IRQ_FALLING,    /**< Falling edge trigger. */
    UC_GPIO_IRQ_BOTH,       /**< Any edge (rising or falling) trigger. */
    UC_GPIO_IRQ_LOW,        /**< Active-low level trigger. */
    UC_GPIO_IRQ_HIGH,       /**< Active-high level trigger. */
} uc_gpio_irq_trig_t;

/** @brief Complete pin configuration passed to uc_gpio_configure(). */
struct uc_gpio_config {
    uc_gpio_dir_t  dir;          /**< Pin direction / drive mode. */
    uc_gpio_pull_t pull;         /**< Pull resistor mode. */
    bool           initial_high; /**< Initial output level when configured as output. */
};

/**
 * @brief   GPIO pin interrupt callback signature (invoked in ISR context).
 * @param   pin   GPIO pin number that triggered.
 * @param   arg   Opaque user argument passed to uc_gpio_irq_attach().
 */
typedef void (*uc_gpio_irq_cb_t)(uint32_t pin, void *arg);

/** @brief Backend operations table implemented by each GPIO controller driver. */
struct uc_gpio_ops {
    uc_err_t (*configure)(struct uc_device *dev, uint32_t pin,
                          const struct uc_gpio_config *cfg);
    uc_err_t (*write)(struct uc_device *dev, uint32_t pin, bool high);
    int32_t  (*read)(struct uc_device *dev, uint32_t pin);
    uc_err_t (*toggle)(struct uc_device *dev, uint32_t pin);
    uc_err_t (*irq_attach)(struct uc_device *dev, uint32_t pin,
                           uc_gpio_irq_trig_t trig, uc_gpio_irq_cb_t cb, void *arg);
    uc_err_t (*irq_enable)(struct uc_device *dev, uint32_t pin, bool enable);
};

/**
 * @brief   Configure direction, pull resistor, and initial output level of a pin.
 * @param   dev   GPIO controller device handle.
 * @param   pin   Pin number on the controller.
 * @param   cfg   Pointer to pin configuration settings.
 * @return  `UC_OK` on success, or negative `uc_err_t` code on failure.
 */
static inline uc_err_t uc_gpio_configure(struct uc_device *dev, uint32_t pin,
                                         const struct uc_gpio_config *cfg)
{
    uc_err_t rc = -UC_EINVAL;

    if ((dev != NULL) && (dev->ops != NULL) && (cfg != NULL)) {
        const struct uc_gpio_ops *ops = (const struct uc_gpio_ops *)dev->ops;
        if (ops->configure != NULL) {
            rc = ops->configure(dev, pin, cfg);
        } else {
            rc = -UC_ENOSYS;
        }
    }

    return rc;
}

/**
 * @brief   Drive a GPIO output pin high or low.
 * @param   dev   GPIO controller device handle.
 * @param   pin   Pin number on the controller.
 * @param   high  `true` to drive logic high, `false` to drive logic low.
 * @return  `UC_OK` on success, or negative `uc_err_t` code on failure.
 */
static inline uc_err_t uc_gpio_write(struct uc_device *dev, uint32_t pin, bool high)
{
    uc_err_t rc = -UC_EINVAL;

    if ((dev != NULL) && (dev->ops != NULL)) {
        const struct uc_gpio_ops *ops = (const struct uc_gpio_ops *)dev->ops;
        if (ops->write != NULL) {
            rc = ops->write(dev, pin, high);
        } else {
            rc = -UC_ENOSYS;
        }
    }

    return rc;
}

/**
 * @brief   Sample the current digital logic level of a GPIO pin.
 * @param   dev   GPIO controller device handle.
 * @param   pin   Pin number on the controller.
 * @return  `0` (low), `1` (high), or negative `uc_err_t` code on failure.
 */
static inline int32_t uc_gpio_read(struct uc_device *dev, uint32_t pin)
{
    int32_t rc = -UC_EINVAL;

    if ((dev != NULL) && (dev->ops != NULL)) {
        const struct uc_gpio_ops *ops = (const struct uc_gpio_ops *)dev->ops;
        if (ops->read != NULL) {
            rc = ops->read(dev, pin);
        } else {
            rc = -UC_ENOSYS;
        }
    }

    return rc;
}

/**
 * @brief   Invert the current latched output level of a GPIO pin.
 * @param   dev   GPIO controller device handle.
 * @param   pin   Pin number on the controller.
 * @return  `UC_OK` on success, or negative `uc_err_t` code on failure.
 */
static inline uc_err_t uc_gpio_toggle(struct uc_device *dev, uint32_t pin)
{
    uc_err_t rc = -UC_EINVAL;

    if ((dev != NULL) && (dev->ops != NULL)) {
        const struct uc_gpio_ops *ops = (const struct uc_gpio_ops *)dev->ops;
        if (ops->toggle != NULL) {
            rc = ops->toggle(dev, pin);
        } else {
            rc = -UC_ENOSYS;
        }
    }

    return rc;
}

/**
 * @brief   Attach an ISR callback and trigger condition to a GPIO pin.
 * @param   dev   GPIO controller device handle.
 * @param   pin   Pin number on the controller.
 * @param   trig  Edge or level trigger mode.
 * @param   cb    Callback invoked from ISR context (must be IRAM-safe on ESP8266).
 * @param   arg   Opaque user argument passed to `cb`.
 * @return  `UC_OK` on success, or negative `uc_err_t` code on failure.
 */
static inline uc_err_t uc_gpio_irq_attach(struct uc_device *dev, uint32_t pin,
                                          uc_gpio_irq_trig_t trig,
                                          uc_gpio_irq_cb_t cb, void *arg)
{
    uc_err_t rc = -UC_EINVAL;

    if ((dev != NULL) && (dev->ops != NULL)) {
        const struct uc_gpio_ops *ops = (const struct uc_gpio_ops *)dev->ops;
        if (ops->irq_attach != NULL) {
            rc = ops->irq_attach(dev, pin, trig, cb, arg);
        } else {
            rc = -UC_ENOSYS;
        }
    }

    return rc;
}

/**
 * @brief   Enable or disable hardware interrupts on a configured GPIO pin.
 * @param   dev     GPIO controller device handle.
 * @param   pin     Pin number on the controller.
 * @param   enable  `true` to enable pin interrupt, `false` to disable.
 * @return  `UC_OK` on success, or negative `uc_err_t` code on failure.
 */
static inline uc_err_t uc_gpio_irq_enable(struct uc_device *dev, uint32_t pin,
                                          bool enable)
{
    uc_err_t rc = -UC_EINVAL;

    if ((dev != NULL) && (dev->ops != NULL)) {
        const struct uc_gpio_ops *ops = (const struct uc_gpio_ops *)dev->ops;
        if (ops->irq_enable != NULL) {
            rc = ops->irq_enable(dev, pin, enable);
        } else {
            rc = -UC_ENOSYS;
        }
    }

    return rc;
}

#endif /* UC_DRIVER_GPIO_H */
