# `cmake/` — Build System Modules & Toolchains

Reusable CMake build logic for Ninja-driven cross-compilation.

## Layout

- `toolchains/` — CMake toolchain files (`xtensa-lx106-elf.cmake`, `arm-none-eabi.cmake`, `host-gcc.cmake`).
- `modules/` — Reusable CMake helpers:
  - Target/board discovery and validation.
  - `uc_autoconf.h` config header generation.
  - Firmware post-build targets (`.bin` image packing, `.map`/`.lst` disassembly, section size reports, `flash`/`monitor`).
  - Cargo / Rust staticlib build integration.

See `docs/build-system.md` for full design details.
