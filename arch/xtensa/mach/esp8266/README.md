# `arch/xtensa/mach/esp8266/` — ESP8266 SoC Support

Bare-metal SoC support for the Espressif ESP8266 (Xtensa LX106 @ 80/160 MHz).

## Layout

- `boot/` — Reset/startup sequence (`call_user_start`), BSS zeroing, data copy, SPI flash cache enable, C/C++ constructor hooks, and jump into SDK `uc_main()`.
- `include/` — MMIO register definitions (`dport`, `gpio`, `iomux`, `uart`, `timer`, `spi`, `i2c`, `rtc`, `wdt`) and Boot ROM function declarations.
- `ld/` — Linker scripts defining `iram1_0_seg`, `dram0_0_seg`, `irom0_0_seg`, and ROM symbol addresses (`esp8266.rom.ld`, `esp8266.flash.4m.ld`).

See `docs/esp8266-bringup.md` for the complete memory map and boot sequence design.
