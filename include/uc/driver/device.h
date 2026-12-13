#ifndef UC_DRIVER_DEVICE_H
#define UC_DRIVER_DEVICE_H

#include <uc/sys/types.h>

/*
 * Lightweight static device descriptor (zero heap allocation).
 * Subsystem drivers populate `ops` with a pointer to their const ops table.
 */
struct uc_device {
    const char *name;
    const void *ops;
    const void *cfg;
    void       *priv;
    bool        initialized;
};

int uc_device_register(struct uc_device *dev);
struct uc_device *uc_device_find(const char *name);

#endif /* UC_DRIVER_DEVICE_H */
