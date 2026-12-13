#include <uc/arch/irq.h>
#include <uc/driver/device.h>
#include <uc/sys/errno.h>

#ifndef UC_DEVICE_REGISTRY_MAX
#define UC_DEVICE_REGISTRY_MAX 16U
#endif

static struct uc_device *s_devices[UC_DEVICE_REGISTRY_MAX];
static size_t s_device_count;

static bool uc_streq(const char *a, const char *b)
{
    if (a == NULL || b == NULL) {
        return false;
    }
    while (*a != '\0' && *b != '\0') {
        if (*a != *b) {
            return false;
        }
        ++a;
        ++b;
    }
    return *a == *b;
}

int uc_device_register(struct uc_device *dev)
{
    if (dev == NULL || dev->name == NULL || dev->ops == NULL) {
        return -UC_EINVAL;
    }

    uc_irq_key_t key = uc_arch_irq_lock();

    for (size_t i = 0; i < s_device_count; ++i) {
        if (s_devices[i] == dev || uc_streq(s_devices[i]->name, dev->name)) {
            uc_arch_irq_unlock(key);
            return -UC_EBUSY;
        }
    }

    if (s_device_count >= UC_DEVICE_REGISTRY_MAX) {
        uc_arch_irq_unlock(key);
        return -UC_ENOMEM;
    }

    s_devices[s_device_count++] = dev;
    uc_arch_irq_unlock(key);
    return UC_OK;
}

struct uc_device *uc_device_find(const char *name)
{
    if (name == NULL) {
        return NULL;
    }

    for (size_t i = 0; i < s_device_count; ++i) {
        if (uc_streq(s_devices[i]->name, name)) {
            return s_devices[i];
        }
    }
    return NULL;
}
