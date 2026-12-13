# `include/` — Public SDK Headers

All public, cross-module headers live under `include/uc/` so applications and drivers include them cleanly as `#include <uc/...>`.

## Subdirectories

- `include/uc/arch/` — Portable CPU/architecture contract (`irq.h`, `barrier.h`, `context.h`, `sections.h`).
- `include/uc/driver/` — Portable driver APIs (`gpio.h`, `uart.h`, `timer.h`, `spi.h`, `i2c.h`, `flash.h`, `device.h`).
- `include/uc/rtos/` — OS Abstraction Layer (`task.h`, `mutex.h`, `sem.h`, `queue.h`, `time.h`).
- `include/uc/sys/` — Common types, error codes (`errno.h`), logging, ring buffers, and compiler attributes.

Generated build configuration (`uc_autoconf.h`) is placed in the active `build/<preset>/generated/include/uc/` directory and added to the include path by CMake.
