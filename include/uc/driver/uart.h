/**
 * @file    uart.h
 * @brief   Portable Universal Asynchronous Receiver-Transmitter (UART) API.
 * @details Declares serial configuration structures, backend ops table, and
 *          inline helpers implemented by SoC drivers in `driver/uart/`.
 */

#ifndef UC_DRIVER_UART_H
#define UC_DRIVER_UART_H

#include <uc/driver/device.h>
#include <uc/sys/errno.h>
#include <uc/sys/types.h>

/** @brief UART frame parity modes. */
typedef enum {
    UC_UART_PARITY_NONE = 0, /**< No parity bit. */
    UC_UART_PARITY_EVEN,     /**< Even parity bit. */
    UC_UART_PARITY_ODD,      /**< Odd parity bit. */
} uc_uart_parity_t;

/** @brief UART line configuration parameters. */
struct uc_uart_config {
    uint32_t         baudrate;  /**< Baud rate in bits per second (e.g. 115200). */
    uint8_t          data_bits; /**< Data word length: 5, 6, 7, or 8 bits. */
    uint8_t          stop_bits; /**< Stop bits: 1 or 2. */
    uc_uart_parity_t parity;    /**< Frame parity selection. */
};

/** @brief Convenience initializer for standard 8N1 serial framing. */
#define UC_UART_CONFIG_DEFAULT_8N1(baud)  \
    ((struct uc_uart_config){             \
        .baudrate  = (baud),              \
        .data_bits = 8U,                  \
        .stop_bits = 1U,                  \
        .parity    = UC_UART_PARITY_NONE, \
    })

/** @brief Backend operations table implemented by each UART controller driver. */
struct uc_uart_ops {
    uc_err_t (*init)(struct uc_device *dev, const struct uc_uart_config *cfg);
    uc_err_t (*deinit)(struct uc_device *dev);
    uc_err_t (*putc)(struct uc_device *dev, uint8_t ch);
    uc_err_t (*getc)(struct uc_device *dev, uint8_t *out_ch);
    uc_err_t (*flush)(struct uc_device *dev);
};

/**
 * @brief   Initialize and configure a UART peripheral.
 * @param   dev   UART device handle.
 * @param   cfg   Line settings (baudrate, data/stop bits, parity).
 * @return  `UC_OK` on success, or negative `uc_err_t` code on failure.
 */
static inline uc_err_t uc_uart_init(struct uc_device *dev,
                                    const struct uc_uart_config *cfg)
{
    uc_err_t rc = -UC_EINVAL;

    if ((dev != NULL) && (dev->ops != NULL) && (cfg != NULL)) {
        const struct uc_uart_ops *ops = (const struct uc_uart_ops *)dev->ops;
        if (ops->init != NULL) {
            rc = ops->init(dev, cfg);
        } else {
            rc = -UC_ENOSYS;
        }
    }

    return rc;
}

/**
 * @brief   Disable interrupts and deinitialize a UART peripheral.
 * @param   dev   UART device handle.
 * @return  `UC_OK` on success, or negative `uc_err_t` code on failure.
 */
static inline uc_err_t uc_uart_deinit(struct uc_device *dev)
{
    uc_err_t rc = -UC_EINVAL;

    if ((dev != NULL) && (dev->ops != NULL)) {
        const struct uc_uart_ops *ops = (const struct uc_uart_ops *)dev->ops;
        if (ops->deinit != NULL) {
            rc = ops->deinit(dev);
        } else {
            rc = -UC_ENOSYS;
        }
    }

    return rc;
}

/**
 * @brief   Transmit a single byte over UART (blocks if TX FIFO is full).
 * @param   dev   UART device handle.
 * @param   ch    Byte to transmit.
 * @return  `UC_OK` on success, or negative `uc_err_t` code on failure.
 */
static inline uc_err_t uc_uart_putc(struct uc_device *dev, uint8_t ch)
{
    uc_err_t rc = -UC_EINVAL;

    if ((dev != NULL) && (dev->ops != NULL)) {
        const struct uc_uart_ops *ops = (const struct uc_uart_ops *)dev->ops;
        if (ops->putc != NULL) {
            rc = ops->putc(dev, ch);
        } else {
            rc = -UC_ENOSYS;
        }
    }

    return rc;
}

/**
 * @brief   Attempt a non-blocking read of one received byte from UART.
 * @param   dev     UART device handle.
 * @param   out_ch  Destination pointer for the received byte.
 * @return  `UC_OK` if a byte was read, `-UC_EAGAIN` if RX FIFO is empty,
 *          or another negative `uc_err_t` code on error.
 */
static inline uc_err_t uc_uart_getc(struct uc_device *dev, uint8_t *out_ch)
{
    uc_err_t rc = -UC_EINVAL;

    if ((dev != NULL) && (dev->ops != NULL) && (out_ch != NULL)) {
        const struct uc_uart_ops *ops = (const struct uc_uart_ops *)dev->ops;
        if (ops->getc != NULL) {
            rc = ops->getc(dev, out_ch);
        } else {
            rc = -UC_ENOSYS;
        }
    }

    return rc;
}

/**
 * @brief   Block until the UART hardware transmit FIFO is completely drained.
 * @param   dev   UART device handle.
 * @return  `UC_OK` on success, or negative `uc_err_t` code on failure.
 */
static inline uc_err_t uc_uart_flush(struct uc_device *dev)
{
    uc_err_t rc = -UC_EINVAL;

    if ((dev != NULL) && (dev->ops != NULL)) {
        const struct uc_uart_ops *ops = (const struct uc_uart_ops *)dev->ops;
        if (ops->flush != NULL) {
            rc = ops->flush(dev);
        } else {
            rc = -UC_ENOSYS;
        }
    }

    return rc;
}

/**
 * @brief   Transmit a raw byte buffer over UART.
 * @param   dev   UART device handle.
 * @param   buf   Pointer to source data buffer (may be NULL only if `len == 0`).
 * @param   len   Number of bytes to transmit.
 * @return  `UC_OK` on success, or negative `uc_err_t` code on failure.
 */
static inline uc_err_t uc_uart_write(struct uc_device *dev, const void *buf,
                                     size_t len)
{
    uc_err_t rc = UC_OK;

    if ((dev == NULL) || ((buf == NULL) && (len > 0U))) {
        rc = -UC_EINVAL;
    } else {
        const uint8_t *bytes = (const uint8_t *)buf;
        for (size_t i = 0U; (i < len) && (rc == UC_OK); ++i) {
            rc = uc_uart_putc(dev, bytes[i]);
        }
    }

    return rc;
}

/**
 * @brief   Transmit a null-terminated C string over UART, expanding `\n` to `\r\n`.
 * @param   dev   UART device handle.
 * @param   str   Null-terminated string to transmit.
 * @return  `UC_OK` on success, or negative `uc_err_t` code on failure.
 */
static inline uc_err_t uc_uart_puts(struct uc_device *dev, const char *str)
{
    uc_err_t rc = UC_OK;

    if ((dev == NULL) || (str == NULL)) {
        rc = -UC_EINVAL;
    } else {
        size_t idx = 0U;
        while ((str[idx] != '\0') && (rc == UC_OK)) {
            if (str[idx] == '\n') {
                rc = uc_uart_putc(dev, (uint8_t)'\r');
            }
            if (rc == UC_OK) {
                rc = uc_uart_putc(dev, (uint8_t)str[idx]);
            }
            ++idx;
        }
    }

    return rc;
}

#endif /* UC_DRIVER_UART_H */
