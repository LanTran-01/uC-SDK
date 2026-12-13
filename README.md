# uC-SDK

A modular, multi-architecture bare-metal & RTOS microcontroller SDK built from scratch with **CMake** and **Ninja**, starting with **ESP8266 (Xtensa LX106)** and designed for clean portability to **ARM**, **RISC-V**, and **Rust (`no_std`)**.

> **Status**: Phase 1 — Architecture documentation and starter folder hierarchy (zero implementation code yet).

## Key Architectural Features

- **Linux-Inspired Architecture Tree (`arch/`)**: Cleanly separates ISA core primitives (`arch/xtensa/`, `arch/arm/`, `arch/riscv/`) from silicon-specific machine code (`arch/xtensa/mach/esp8266/`) and PCB definitions (`boards/`).
- **Pure Bare-Metal First on ESP8266**: Direct ROM boot targeting 4 MB ESP-12E boards (NodeMCU / Wemos D1 Mini) with an isolated `vendor/` extension seam for optional Wi-Fi binary blobs later.
- **CMake + Ninja From Scratch (`cmake/`, `build/`)**: Explicit cross-toolchains, CMake Presets generating `uc_autoconf.h`, gitignored `build/<preset>/` outputs, and a Python CLI (`tools/`).
- **Subsystem Driver Model (`include/`, `driver/`)**: Public portable headers in `include/uc/` backed by Linux-style driver subsystems in `driver/` (`gpio`, `uart`, `timer`, `spi`, `i2c`, `flash`, `net`).
- **Pluggable RTOS (`rtos/`)**: Unified OSAL supporting `rtos/none/` (bare-metal bring-up), `rtos/uc_rtos/` (custom minimal preemptive RTOS), and future adapters (`rtos/port/freertos/`).
- **Gradual Rust Porting (`rust/`)**: CMake-integrated `no_std` Cargo workspace (`uc-sys`, `uc-hal`, `uc-rtos`, `uc-app-rt`) linking Rust static libraries into firmware images.

## Top-Level Layout

| Directory | Purpose |
|---|---|
| `arch/` | CPU ISA cores (`xtensa`, `arm`, `riscv`) and `mach/<soc>/` silicon startup, registers, linker scripts |
| `boards/` | Board-level pinouts, crystal/flash defaults, and early board init (`boards/esp8266/nodemcu`, `wemos_d1_mini`) |
| `driver/` | Peripheral driver subsystems (`core`, `gpio`, `uart`, `timer`, `spi`, `i2c`, `flash`, `net`) |
| `include/` | Public SDK headers (`#include <uc/...>`) |
| `rtos/` | Pluggable OSAL (`none`, `uc_rtos`, `port/freertos`) |
| `rust/` | CMake-integrated Rust `no_std` workspace (`uc-sys`, `uc-hal`, `uc-rtos`, `uc-app-rt`) |
| `app/` | Selectable firmware applications (`blinky`, `uart_console`, `rtos_demo`, `rust_blinky`) |
| `cmake/` | Cross-compiler toolchains and reusable CMake build modules |
| `tools/` | Python CLI, toolchain setup/doctor, ESP8266 `.bin` image packer, and `esptool`/serial monitor wrappers |
| `vendor/` | Reserved for future isolated third-party stacks or optional ESP8266 Wi-Fi binary blobs |
| `build/` | Gitignored firmware build output directory (`build/<preset>/`) |
| `docs/` | Architecture, directory map, build design, ESP8266 bring-up, driver, RTOS, Rust, and roadmap docs |

## Documentation

Start with [`docs/README.md`](docs/README.md):

- [System Architecture & ADRs](docs/architecture.md)
- [Directory Structure & Placement Rules](docs/directory-structure.md)
- [Build System Design (CMake + Ninja + `tools/`)](docs/build-system.md)
- [ESP8266 Bare-Metal Bring-Up Design](docs/esp8266-bringup.md)
- [Driver & HAL Model](docs/driver-model.md)
- [RTOS & OSAL Design](docs/rtos-design.md)
- [Rust Porting & Integration Design](docs/rust-porting.md)
- [Implementation Roadmap](docs/roadmap.md)
