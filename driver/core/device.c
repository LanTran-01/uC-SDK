/**
 * @file    device.c
 * @brief   Freestanding zero-malloc global device registry.
 * @details Implements `include/uc/driver/device.h` using a fixed-size static
 *          pointer table protected by `uc_arch_irq_lock/unlock` so drivers can
 *          register and look up devices safely without heap allocation.
 */

#include <uc/arch/irq.h>
#include <uc/driver/device.h>
#include <uc/sys/errno.h>

#ifndef UC_DEVICE_REGISTRY_MAX
/** @brief Maximum number of simultaneously registered static devices. */
#define UC_DEVICE_REGISTRY_MAX 16U
#endif

static struct uc_device *s_devices[UC_DEVICE_REGISTRY_MAX];
static size_t s_device_count = 0U;

/**
 * @brief   Compare two null-terminated ASCII strings for exact equality.
 * @param   a  First string pointer.
 * @param   b  Second string pointer.
 * @return  `true` if both strings are non-NULL and identical, else `false`.
 */
static bool uc_streq(const char *a, const char *b)
{
    bool equal = false;

    if ((a != NULL) && (b != NULL)) {
        size_t idx = 0U;
        while ((a[idx] != '\0') && (b[idx] != '\0') && (a[idx] == b[idx])) {
            ++idx;
        }
        equal = (a[idx] == b[idx]);
    }

    return equal;
}

uc_err_t uc_device_register(struct uc_device *dev)
{
    uc_err_t rc = UC_OK;

    if ((dev == NULL) || (dev->name == NULL) || (dev->ops == NULL)) {
        rc = -UC_EINVAL;
    } else {
        uc_irq_key_t key = uc_arch_irq_lock();
        bool duplicate = false;

        for (size_t i = 0U; (i < s_device_count) && (!duplicate); ++i) {
            if ((s_devices[i] == dev) || uc_streq(s_devices[i]->name, dev->name)) {
                duplicate = true;
            }
        }

        if (duplicate) {
            rc = -UC_EBUSY;
        } else if (s_device_count >= UC_DEVICE_REGISTRY_MAX) {
            rc = -UC_ENOMEM;
        } else {
            s_devices[s_device_count] = dev;
            ++s_device_count;
            rc = UC_OK;
        }

        uc_arch_irq_unlock(key);
    }

    return rc;
}

struct uc_device *uc_device_find(const char *name)
{
    struct uc_device *found = NULL;

    if (name != NULL) {
        for (size_t i = 0U; (i < s_device_count) && (found == NULL); ++i) {
            if (uc_streq(s_devices[i]->name, name)) {
                found = s_devices[i];
            }
        }
    }

    return found;
}
