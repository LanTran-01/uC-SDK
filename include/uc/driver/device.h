/**
 * @file    device.h
 * @brief   Zero-malloc static device descriptor and registry contract.
 * @details Every peripheral driver exposes one or more statically allocated
 *          `struct uc_device` instances registered during board/driver init.
 */

#ifndef UC_DRIVER_DEVICE_H
#define UC_DRIVER_DEVICE_H

#include <uc/sys/types.h>

/**
 * @brief   Generic hardware device descriptor.
 * @details Uses lightweight immutable ops pointers (`ops`) and static config
 *          (`cfg`) to support multiple controller instances without dynamic
 *          memory allocation.
 */
struct uc_device {
    const char *name;        /**< Unique human-readable device name (e.g. "uart0"). */
    const void *ops;         /**< Pointer to subsystem-specific const ops table. */
    const void *cfg;         /**< Immutable hardware/board configuration struct. */
    void       *priv;        /**< Mutable RAM state owned by the driver. */
    bool        initialized; /**< True once the device has been initialized. */
};

/**
 * @brief   Register a statically allocated device with the global registry.
 * @param   dev   Non-NULL pointer to a device descriptor with valid `name` and `ops`.
 * @return  `UC_OK` on success, `-UC_EINVAL` if invalid, `-UC_EBUSY` if already
 *          registered, or `-UC_ENOMEM` if the static registry is full.
 */
uc_err_t uc_device_register(struct uc_device *dev);

/**
 * @brief   Look up a registered device by name.
 * @param   name  Null-terminated device name (e.g. "gpio0", "uart0").
 * @return  Pointer to matching `struct uc_device`, or `NULL` if not found.
 */
struct uc_device *uc_device_find(const char *name);

#endif /* UC_DRIVER_DEVICE_H */
