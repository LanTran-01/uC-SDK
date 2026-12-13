# Build System Design (CMake + Ninja + `tools/`)

## 1. Overview

`uC-SDK` uses **CMake (>= 3.24)** with the **Ninja** generator as its single source of truth for configuring, cross-compiling, linking, and post-processing firmware images. A lightweight Python CLI in `tools/cli/` provides ergonomic shortcuts for everyday workflows (toolchain check, configure, build, size report, flash, monitor).

```mermaid
flowchart LR
    PRESET["CMakePresets.json\n(-DUC_BOARD, -DUC_APP, -DUC_RTOS)"]
    TC["cmake/toolchains/\nxtensa-lx106-elf.cmake"]
    CMAKE["Root CMakeLists.txt\n+ cmake/modules/"]
    CONF["build/<preset>/generated/\ninclude/uc/uc_autoconf.h"]
    NINJA["Ninja Build\n(build/<preset>/build.ninja)"]
    CARGO["Optional Cargo Build\n(rust/ -> libuc_rust.a)"]
    ELF["firmware/<app>.elf\n+ .map + .lst"]
    BIN["tools/image/\n0x00000.bin + 0x10000.bin"]
    FLASH["tools/flash/\nesptool + serial monitor"]

    PRESET --> CMAKE
    TC --> CMAKE
    CMAKE --> CONF
    CMAKE --> NINJA
    NINJA --> CARGO
    CARGO --> ELF
    NINJA --> ELF
    ELF --> BIN
    BIN --> FLASH
```

---

## 2. Target Graph & Static Library Composition

Rather than globbing source files indiscriminately, each subsystem registers an explicit CMake library target with strict `PUBLIC` / `PRIVATE` include visibility:

| CMake Target | Directory | Type | Responsibility |
|---|---|---|---|
| `uc_headers` | `include/` | `INTERFACE` | Exposes `include/` and generated `uc_autoconf.h` |
| `uc_arch` | `arch/<isa>/` | `OBJECT` / `STATIC` | CPU core + `mach/<soc>` startup, vectors, IRQ, linker script flags |
| `uc_board` | `boards/<soc>/<board>/` | `STATIC` | Board pinout header + `board_init()` |
| `uc_driver` | `driver/` | `STATIC` | Enabled subsystem drivers selected by config options |
| `uc_rtos` | `rtos/` | `STATIC` | Selected backend (`none`, `uc_rtos`, or `freertos`) + OSAL |
| `uc_rust` | `rust/` | `STATIC` (optional) | Imported Cargo `staticlib` when `UC_ENABLE_RUST=ON` |
| `uc_sdk` | root | `INTERFACE` | Convenience umbrella target linking `uc_arch`, `uc_board`, `uc_driver`, `uc_rtos` |
| `<app>.elf` | `app/<name>/` | `EXECUTABLE` | Final linked ELF with `--gc-sections`, `.map`, and post-build `.bin` targets |

> **Important for embedded linking**: Startup assembly (`crt0`) and interrupt vectors must be linked as `OBJECT` libraries (or with `--whole-archive` / `KEEP()` in the linker script) so `--gc-sections` never drops entry symbols or weak vector handlers.

---

## 3. Configuration System (`uc_autoconf.h`)

Build-time configuration flows through three ordered layers:

1. **Board Defaults** (`boards/<soc>/<board>/board.cmake`):
   - Sets `UC_ARCH=xtensa`, `UC_CPU=lx106`, `UC_SOC=esp8266`
   - Sets default `UC_XTAL_FREQ_MHZ=26`, `UC_FLASH_SIZE_MB=4`, `UC_FLASH_MODE=dio`
2. **CMake Presets / CLI Cache Overrides** (`CMakePresets.json` or `-D...`):
   - `UC_APP` (e.g., `blinky`, `uart_console`, `rtos_demo`, `rust_blinky`)
   - `UC_RTOS` (`none` | `uc_rtos` | `freertos`)
   - `UC_ENABLE_RUST` (`ON` | `OFF`)
   - `UC_LOG_LEVEL` (`0..4`)
   - Per-driver switches (`UC_DRV_GPIO`, `UC_DRV_UART`, `UC_DRV_TIMER`, `UC_DRV_SPI`, `UC_DRV_I2C`)
3. **Generated Header** (`build/<preset>/generated/include/uc/uc_autoconf.h`):
   - Generated via CMake `configure_file()` from a template in `cmake/modules/`.
   - Emits `#define CONFIG_UC_*` macros so C, assembly (`.S`), and Rust (`uc-sys` build script) all read a single canonical configuration.
   - **Future Kconfig path**: Because all source code consumes `CONFIG_UC_*` macros from `uc_autoconf.h`, adding a `Kconfig` + `menuconfig` frontend later only swaps the generator step without changing driver/RTOS code.

---

## 4. Toolchain Files (`cmake/toolchains/`)

Cross-compilers are strictly specified via CMake toolchain files (never hardcoded in `CMakeLists.txt`):

- **`xtensa-lx106-elf.cmake`** (ESP8266):
  - Compiler: `xtensa-lx106-elf-gcc` / `g++` / `objcopy` / `objdump` / `size`
  - Critical flags: `-mlongcalls`, `-mtext-section-literals`, `-ffunction-sections`, `-fdata-sections`, `-nostdlib`, `-fno-builtin` (or freestanding `libgcc` only)
  - Sets `CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY` so compiler checks succeed without a host OS runtime.
- **`arm-none-eabi.cmake`** (Future ARM Cortex-M):
  - Compiler: `arm-none-eabi-gcc`
  - Flags parameterized by MCU core (`-mcpu=cortex-m4 -mthumb ...`).
- **`host-gcc.cmake`** (Host Unit Tests):
  - Native host compiler for running pure-logic unit tests (ring buffers, scheduler state machine, protocol parsers) without hardware.

### Toolchain Discovery Order

1. Explicit `UC_TOOLCHAIN_DIR` cache variable or environment variable.
2. Managed local install under `tools/.toolchains/` (installed by `tools/toolchain/`).
3. System `PATH`.

---

## 5. Planned Presets & Commands

Once Phase 2 (CMake skeleton) is implemented, standard workflows will look like:

```bash
# Direct CMake + Ninja workflow
cmake --preset esp8266-nodemcu -DUC_APP=blinky
cmake --build --preset esp8266-nodemcu
cmake --build --preset esp8266-nodemcu --target flash
cmake --build --preset esp8266-nodemcu --target size

# Unified Python CLI workflow (tools/cli/uc.py)
./tools/cli/uc.py doctor                 # Verify cmake, ninja, xtensa-lx106-elf-gcc, esptool, rustc
./tools/cli/uc.py build esp8266-nodemcu --app blinky
./tools/cli/uc.py flash esp8266-nodemcu --port /dev/cu.usbserial-*
./tools/cli/uc.py monitor --port /dev/cu.usbserial-* --baud 74880
```

---

## 6. Post-Build Firmware Artifacts

Every firmware build in `build/<preset>/firmware/` produces:

- `<app>.elf` — Linked ELF with DWARF debug symbols.
- `<app>.map` — Linker memory map for auditing IRAM / DRAM / IROM usage.
- `<app>.lst` — Disassembly listing (`objdump -d -S`) for low-level debugging.
- `<app>-0x00000.bin` & `<app>-0x10000.bin` — ESP8266 direct ROM boot flash images generated by `tools/image/`.
- Automatic post-build section size summary printed by Ninja (`IRAM`, `DRAM`, `IROM` utilization percentages).
