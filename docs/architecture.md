# uC-SDK System Architecture

## 1. Vision & Design Goals

**uC-SDK** is a modular, multi-architecture embedded SDK built from scratch using **CMake** and **Ninja**, inspired by Linux's architecture/driver separation while remaining lightweight enough for resource-constrained microcontrollers such as the **ESP8266** (Xtensa LX106, ~32 KB IRAM, ~80 KB DRAM).

Core principles:
1. **Bare-Metal First**: Bring up hardware cleanly from reset vector and MMIO registers without hidden vendor frameworks. Optional proprietary blobs (e.g., ESP8266 Wi-Fi PHY/RF) are strictly isolated in `vendor/` in a later phase.
2. **Strict Layering**: Every layer depends only on layers beneath it through stable public headers in `include/uc/`.
3. **Multi-Architecture by Construction**: Target ISA/SoC details are confined to `arch/<isa>/` and `boards/<soc>/<board>/`, enabling smooth expansion from `xtensa/esp8266` to `arm` (Cortex-M) and `riscv`.
4. **Pluggable RTOS**: Applications and drivers target a single OSAL (`include/uc/rtos/`), allowing identical code to run bare-metal (`rtos/none/`), on our custom kernel (`rtos/uc_rtos/`), or on an external RTOS (`rtos/port/freertos/`).
5. **Gradual Rust Porting**: Rust integrates cleanly via a CMake-driven Cargo workspace (`rust/`) that binds to C headers (`uc-sys`), exposes safe `no_std` APIs (`uc-hal`, `uc-rtos`), and links as static libraries into firmware images.
6. **Zero-Magic Build System**: Pure CMake + Ninja with explicit toolchains (`cmake/toolchains/`), presets (`CMakePresets.json`), and a thin Python developer CLI (`tools/cli/`).

---

## 2. Architectural Layers

```mermaid
flowchart TD
    APP["app/ (Firmware Applications: C & Rust)"]
    RUST["rust/ (uc-hal, uc-rtos, uc-sys staticlibs)"]
    RTOS["rtos/ (OSAL: none | uc_rtos | port/freertos)"]
    DRV["driver/ (Subsystems: gpio, uart, timer, spi, i2c, flash, net)"]
    BRD["boards/ (Board pinouts, crystal/flash config, board_init)"]
    ARCH["arch/<isa>/ (CPU core + mach/<soc>: boot, ld, regs, IRQ, ctx switch)"]
    INC["include/uc/ (Public Contracts: arch, driver, rtos, sys)"]
    VND["vendor/ (Optional future blobs: ESP8266 Wi-Fi/PHY, lwIP)"]

    APP --> INC
    APP --> RUST
    RUST --> INC
    APP --> RTOS
    APP --> DRV
    APP --> BRD
    RTOS --> INC
    RTOS --> ARCH
    DRV --> INC
    DRV --> ARCH
    DRV -. optional .-> VND
    BRD --> INC
    BRD --> ARCH
    ARCH --> INC
```

### Layer Dependency Rules (Enforced by CMake Targets)

| Layer | Allowed Dependencies | Forbidden Dependencies |
|---|---|---|
| `include/uc/` | Standard freestanding C headers (`stdint.h`, `stddef.h`, `stdbool.h`), generated `uc_autoconf.h` | Any private `arch/`, `driver/`, `rtos/`, `app/`, or `vendor/` header |
| `arch/<isa>/` | `include/uc/arch/`, `include/uc/sys/`, own private headers | `app/`, `driver/`, `rtos/`, `rust/`, `vendor/` |
| `boards/<soc>/<board>/` | `include/uc/`, `arch/<isa>/mach/<soc>/` | `app/`, `rust/` |
| `driver/<subsystem>/` | `include/uc/`, `arch/<isa>/mach/<soc>/` (for SoC backends), `rtos` OSAL (locks/delays only) | `app/`, other unrelated driver internals |
| `rtos/` | `include/uc/rtos/`, `include/uc/arch/` (context switch, IRQ disable, tick) | `app/`, `boards/`, `vendor/` (except explicit ports) |
| `rust/` | `include/uc/` (via `uc-sys` FFI), CMake-built `uc_sdk` static libs | Direct dependency on `app/` |
| `app/` | `include/uc/`, `boards/`, optional `rust/` crates | Reaching into private `arch/` register files directly (except bring-up diagnostics) |

---

## 3. Boot-to-Application Control Flow

Every supported architecture follows the same unified startup contract:

```mermaid
sequenceDiagram
    participant ROM as Boot ROM / Reset Vector
    participant ARCH as arch/<isa>/mach/<soc>/boot
    participant BRD as boards/<soc>/<board>
    participant RTOS as rtos/ (none or uc_rtos)
    participant APP as app/<name>

    ROM->>ARCH: Reset / call_user_start()
    Note over ARCH: 1. Disable WDT (if needed) & mask IRQs<br/>2. Zero .bss, copy .data if RAM-loaded<br/>3. Enable flash IROM cache (ESP8266)<br/>4. Install vector table (VECBASE / VTOR)<br/>5. Init clocks & early console
    ARCH->>BRD: board_early_init()
    ARCH->>RTOS: uc_rtos_init()
    RTOS->>APP: uc_app_main() (direct call or root task)
    Note over RTOS,APP: If uc_rtos is active, uc_rtos_start() starts scheduler
```

---

## 4. Key Architectural Decisions (ADRs)

| ID | Decision | Rationale |
|---|---|---|
| **ADR-001** | Pure bare-metal ESP8266 bring-up first; Wi-Fi blobs deferred to `vendor/` | Keeps Phase 1–5 small, debuggable, open-source, and free of Espressif binary coupling while preserving a clean `driver/net/` + `vendor/` seam for Wi-Fi later. |
| **ADR-002** | `build/` is gitignored firmware output; `cmake/` holds build scripts | Matches standard CMake/Ninja conventions and ensures `rm -rf build/*` never deletes build logic. |
| **ADR-003** | Linux-style `arch/<isa>/mach/<soc>/` + top-level `boards/` | Separates ISA primitives (Xtensa LX106), SoC silicon (ESP8266), and PCB wiring (NodeMCU vs Wemos D1 Mini) cleanly. |
| **ADR-004** | CMake Presets + generated `uc_autoconf.h` first; Kconfig optional later | Zero external config-tool friction during bring-up; `uc_autoconf.h` matches the Kconfig header contract so adding `menuconfig` later requires zero C code changes. |
| **ADR-005** | Linux-style `driver/<subsystem>/` with lightweight ops structs | Keeps drivers discoverable by capability (`gpio`, `uart`, `spi`) while allowing multiple instances (e.g., UART0 + UART1, external GPIO expanders) without heavy runtime overhead. |
| **ADR-006** | Pluggable OSAL (`rtos/none`, `rtos/uc_rtos`, `rtos/port/freertos`) | Allows bare-metal bring-up first, learning/building a custom RTOS next, and swapping in FreeRTOS if needed for vendor Wi-Fi blobs later. |
| **ADR-007** | CMake-integrated Cargo workspace in `rust/` | Allows incremental C-to-Rust migration and dual C/Rust apps without splitting the build system or breaking ESP8266 C bring-up. |
| **ADR-008** | Direct ESP8266 ROM boot targeting 4MB ESP-12E boards | Eliminates 2nd-stage bootloader complexity during initial bring-up; a custom OTA bootloader can be layered cleanly later. |

---

## 5. Naming & Coding Conventions (For Upcoming Implementation)

- **C Standard**: C11 (`-std=c11`), freestanding-friendly (`-ffreestanding` where appropriate, `-fno-common`, `-Wall -Wextra -Werror`).
- **Public Symbol Prefix**: `uc_` for functions/types, `UC_` for macros/enums, `CONFIG_UC_` for build-generated options in `uc_autoconf.h`.
- **Header Guards**: `UC_<SUBSYSTEM>_<FILE>_H` (e.g., `UC_DRIVER_GPIO_H`).
- **Error Handling**: Negative `int` error codes defined in `include/uc/sys/errno.h` (`UC_OK = 0`, `-UC_EINVAL`, `-UC_ETIMEDOUT`, `-UC_ENODEV`, `-UC_EBUSY`, `-UC_ENOMEM`).
- **Memory Section Attributes (ESP8266 critical)**:
  - `UC_IRAM_TEXT` — Must live in IRAM (ISRs, flash-cache disabled code, context switch).
  - `UC_IROM_TEXT` — Default flash-cached code section (`.irom0.text`) to preserve scarce 32 KB IRAM.
  - `UC_RODATA_FLASH` — Read-only tables stored in 4-byte-aligned flash `.irom.text` when needed.
