#ifndef UC_DRIVER_UART_H
#define UC_DRIVER_UART_H

#include <uc/driver/device.h>
#include <uc/sys/errno.h>
#include <uc/sys/types.h>

typedef enum {
    UC_UART_PARITY_NONE = 0,
    UC_UART_PARITY_EVEN,
    UC_UART_PARITY_ODD,
} uc_uart_parity_t;

struct uc_uart_config {
    uint32_t         baudrate;
    uint8_t          data_bits; /* 5, 6, 7, or 8 */
    uint8_t          stop_bits; /* 1 or 2 */
    uc_uart_parity_t parity;
};

#define UC_UART_CONFIG_DEFAULT_8N1(baud) \
    ((struct uc_uart_config){            \
        .baudrate  = (baud),             \
        .data_bits = 8U,                 \
        .stop_bits = 1U,                 \
        .parity    = UC_UART_PARITY_NONE,\
    })

struct uc_uart_ops {
    int (*init)(struct uc_device *dev, const struct uc_uart_config *cfg);
    int (*deinit)(struct uc_device *dev);
    int (*putc)(struct uc_device *dev, uint8_t ch);
    int (*getc)(struct uc_device *dev, uint8_t *out_ch);
    int (*flush)(struct uc_device *dev);
};

static inline int uc_uart_init(struct uc_device *dev,
                               const struct uc_uart_config *cfg)
{
    if (dev == NULL || dev->ops == NULL || cfg == NULL) {
        return -UC_EINVAL;
    }
    const struct uc_uart_ops *ops = (const struct uc_uart_ops *)dev->ops;
    return ops->init ? ops->init(dev, cfg) : -UC_ENOSYS;
}

static inline int uc_uart_deinit(struct uc_device *dev)
{
    if (dev == NULL || dev->ops == NULL) {
        return -UC_EINVAL;
    }
    const struct uc_uart_ops *ops = (const struct uc_uart_ops *)dev->ops;
    return ops->deinit ? ops->deinit(dev) : -UC_ENOSYS;
}

static inline int uc_uart_putc(struct uc_device *dev, uint8_t ch)
{
    if (dev == NULL || dev->ops == NULL) {
        return -UC_EINVAL;
    }
    const struct uc_uart_ops *ops = (const struct uc_uart_ops *)dev->ops;
    return ops->putc ? ops->putc(dev, ch) : -UC_ENOSYS;
}

static inline int uc_uart_getc(struct uc_device *dev, uint8_t *out_ch)
{
    if (dev == NULL || dev->ops == NULL || out_ch == NULL) {
        return -UC_EINVAL;
    }
    const struct uc_uart_ops *ops = (const struct uc_uart_ops *)dev->ops;
    return ops->getc ? ops->getc(dev, out_ch) : -UC_ENOSYS;
}

static inline int uc_uart_flush(struct uc_device *dev)
{
    if (dev == NULL || dev->ops == NULL) {
        return -UC_EINVAL;
    }
    const struct uc_uart_ops *ops = (const struct uc_uart_ops *)dev->ops;
    return ops->flush ? ops->flush(dev) : -UC_ENOSYS;
}

static inline int uc_uart_write(struct uc_device *dev, const void *buf, size_t len)
{
    if (dev == NULL || (buf == NULL && len > 0U)) {
        return -UC_EINVAL;
    }
    const uint8_t *bytes = (const uint8_t *)buf;
    for (size_t i = 0; i < len; ++i) {
        int rc = uc_uart_putc(dev, bytes[i]);
        if (rc != UC_OK) {
            return rc;
        }
    }
    return (int)len;
}

static inline int uc_uart_puts(struct uc_device *dev, const char *str)
{
    if (dev == NULL || str == NULL) {
        return -UC_EINVAL;
    }
    int count = 0;
    while (*str != '\0') {
        if (*str == '\n') {
            int rc = uc_uart_putc(dev, (uint8_t)'\r');
            if (rc != UC_OK) {
                return rc;
            }
        }
        int rc = uc_uart_putc(dev, (uint8_t)*str++);
        if (rc != UC_OK) {
            return rc;
        }
        ++count;
    }
    return count;
}

#endif /* UC_DRIVER_UART_H */
