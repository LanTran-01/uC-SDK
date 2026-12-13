# `tools/` — Developer CLI & Automation Scripts

Python-based tooling supporting `uC-SDK` builds, toolchain management, firmware packaging, and flashing.

## Layout

- `cli/` — Unified developer CLI (`uc.py`) wrapping `cmake --preset`, `ninja`, image generation, flashing, and serial monitor.
- `toolchain/` — Environment doctor & downloader/setup helpers for `xtensa-lx106-elf-gcc`, `arm-none-eabi-gcc`, `esptool`, and Espressif `rustc` (`espup`).
- `image/` — ESP8266 `.elf` to flashable `.bin` firmware packer (v1 direct ROM boot segments `0x00000` / `0x10000`).
- `flash/` — Thin wrappers over `esptool` and serial console monitoring (supporting ESP8266's 74880 boot baud rate).
