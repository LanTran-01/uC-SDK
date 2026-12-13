# `arch/xtensa/` — Xtensa Architecture

Xtensa ISA implementation for `uC-SDK`.

## Layout

- `include/` — Architecture-internal headers (special registers `SAR`, `PS`, `VECBASE`, `INTENABLE`, `CCOUNT`, memory/cache barriers, `IRAM_ATTR`/`IROM_ATTR` macros).
- `core/lx106/` — Xtensa LX106 (Call0 ABI, no hardware FPU, 32-bit) core routines for ESP8266: exception dispatch, interrupt masking, cycle counter, and RTOS context switching.
- `core/lx6/` — Placeholder for future Xtensa LX6 (Windowed ABI, hardware FPU, dual-core) support for ESP32 porting.
- `mach/esp8266/` — Espressif ESP8266 SoC bring-up, register headers, ROM linkage, and linker scripts.
