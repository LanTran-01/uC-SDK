# ANTIGRAVITY.md — Session Memory & Engineering Context

> **Purpose**: Read this file first at the start of any new session to restore full project context, locked design decisions, current progress, and coding standards without scanning the entire repository. Keep this file updated after every completed milestone.

---

## 1. Project Identity & Locked Architectural Decisions (ADRs)

- **Repo**: `uC-SDK` — modular, multi-architecture bare-metal & RTOS microcontroller SDK built from scratch with **CMake (>= 3.24)** + **Ninja**.
- **Primary Target**: **ESP8266EX** (Xtensa LX106, Call0 ABI, 32 KB IRAM, 80 KB DRAM, 4 MB flash) using **direct Mask ROM boot** (v1 image: `0x00000.bin` + `0x10000.bin`, no 2nd-stage bootloader yet).
- **Bare-Metal First**: Pure register-level bring-up + verified Mask ROM helpers (`Cache_Read_Enable`, `ets_wdt_disable`). Optional Espressif Wi-Fi binary blobs are deferred and isolated in `vendor/`.
- **Linux-Style Layering**:
  - `include/uc/` — Public portable headers (`#include <uc/...>`). Zero `#include` of private `arch/` or `driver/` internals.
  - `arch/<isa>/` — `include/` (ISA-private headers), `core/<core>/` (CPU core assembly/IRQ/context switch), `mach/<soc>/` (`boot/`, `include/` MMIO/ROM maps, `ld/` linker scripts).
  - `boards/<soc>/<board>/` — `board.cmake` + `board.h` + `board.c` (PCB pinouts, LEDs, console UART).
  - `driver/<subsystem>/` — `core/` static zero-malloc device registry + subsystem implementations (`gpio/`, `uart/`, etc.) implementing `include/uc/driver/` ops structs.
  - `rtos/` — Pluggable OSAL (`none`, planned `uc_rtos`, planned `port/freertos`).
  - `rust/` — Planned CMake-integrated `no_std` Cargo workspace (`uc-sys`, `uc-hal`, `uc-rtos`, `uc-app-rt`).
  - `cmake/` — Cross-toolchains (`toolchains/`) & helper modules (`modules/`); `build/` is gitignored build output (`build/<preset>/`, tracked only via `build/README.md`).
  - `app/` — Selectable apps via `-DUC_APP=<name>`.
  - `tools/` — Planned Python CLI (`uc.py`), toolchain bootstrap, `.bin` image packer, `esptool`/monitor wrappers.

---

## 2. Current Implementation Status

### Completed
- **Phase 1 — Docs & Starter Skeleton**: Complete (`docs/*.md`, per-folder `README.md`, `.gitignore`).
- **Public Contracts (`include/uc/`)**:
  - `sys/`: `compiler.h`, `types.h`, `errno.h`, `init.h`
  - `arch/`: `sections.h`, `barrier.h`, `irq.h`, `cpu.h`, `context.h`
  - `driver/`: `device.h`, `gpio.h`, `uart.h`
  - `board.h`
- **ESP8266 `arch/xtensa/` Port**:
  - `include/`: `xtensa_specreg.h`, `xtensa_frame.h`, `xtensa_asm.h`
  - `core/lx106/`: `vectors.S` (`xt_vecbase` at `0x40100000`), `context.S` (96-byte Call0 frame, `uc_arch_start_first_task`), `irq.c` (IRAM-safe, zero libgcc calls), `cpu.c`
  - `core/lx6/`: `.gitkeep` placeholder for future ESP32 porting
  - `mach/esp8266/include/`: `esp8266_soc.h`, `esp8266_dport_regs.h`, `esp8266_gpio_regs.h`, `esp8266_iomux_regs.h`, `esp8266_uart_regs.h`, `esp8266_timer_regs.h`, `esp8266_wdt_regs.h`, `esp8266_rom.h`
  - `mach/esp8266/ld/`: `esp8266.rom.ld`, `esp8266.flash.4m.ld`
  - `mach/esp8266/boot/`: `crt0.S` (`call_user_start`, BSS zero, `callx0` to IROM), `soc_init.c`
- **Drivers & Boards**:
  - `driver/core/device.c` (zero-malloc static registry)
  - `driver/gpio/esp8266_gpio.{h,c}` (GPIO0..15 + RTC GPIO16 + IRAM-safe GPIO ISR)
  - `driver/uart/esp8266_uart.{h,c}` (UART0 full-duplex + UART1 TX-only, 80 MHz APB divider)
  - `boards/esp8266/nodemcu/` & `boards/esp8266/wemos_d1_mini/` (`board.cmake`, `CMakeLists.txt`, `board.h`, `board.c`)
- **Build System & Starter Apps**:
  - Root `CMakeLists.txt`, `CMakePresets.json` (`esp8266-nodemcu`, `esp8266-nodemcu-uart`, `esp8266-wemos-d1-mini`, `host-check`)
  - `cmake/toolchains/{xtensa-lx106-elf,arm-none-eabi,host-gcc}.cmake`
  - `cmake/modules/{uc_config.cmake,uc_autoconf.h.in,uc_firmware.cmake}`
  - Subsystem `CMakeLists.txt` in `include/`, `arch/`, `arch/xtensa/`, `driver/`, `rtos/`, `app/`
  - `app/blinky/` & `app/uart_console/`
- **Coding Standard & Documentation Pass**:
  - All C/ASM/LD/CMake files updated with structured `@file`/`@brief`/`@details`/`@param`/`@return` docblocks and MISRA C:2012 compliance fixes.

### Up Next (Prioritized Backlog)
1. **`tools/` CLI & Toolchain Bootstrap**: Implement `tools/cli/uc.py` (`doctor`, `build`, `size`, `flash`, `monitor`) and `tools/toolchain/` helper to install `xtensa-lx106-elf-gcc` + `esptool`, then compile and verify the first real `blinky.elf` + `0x00000.bin` / `0x10000.bin`!
2. **Phase 4 Drivers**: `driver/timer/esp8266_frc.c` (1 kHz tick + us delay), `driver/spi/`, `driver/i2c/`, `driver/flash/`.
3. **Phase 5 Custom RTOS**: `include/uc/rtos/` OSAL headers + `rtos/uc_rtos/` preemptive scheduler + `app/rtos_demo/`.
4. **Phase 6 Rust Porting**: `rust/` Cargo workspace (`uc-sys`, `uc-hal`, `uc-rtos`, `uc-app-rt`) + CMake Cargo module + `app/rust_blinky/`.
5. **Phase 7 Multi-Arch**: `arch/arm/` Cortex-M port (`arm-none-eabi-gcc` is already installed locally).

---

## 3. Mandatory Coding & Documentation Rules

All new C, Assembly, Linker, and CMake files MUST follow:

1. **MISRA C:2012 Rules**:
   - Strict ISO C11 (`-std=c11 -Wall -Wextra -Werror`, `C_EXTENSIONS OFF`); no GNU statement expressions `({ ... })`.
   - Fixed-width types only (`uint32_t`, `int32_t`, `uint8_t`, `uc_err_t`, `bool`, `size_t`) — avoid plain `int`/`unsigned` (Dir 4.6).
   - Every non-`static` function has a visible prior prototype in a header (Rule 8.4) with named parameters (Rule 8.2).
   - Explicit `U`/`UL` suffixes on unsigned literals; `UC_*` error codes typed as `int32_t` (Rule 10.1/10.3).
   - Explicit boolean tests (`ptr != NULL`, `(val & mask) != 0U`, Rule 14.4) and explicit parentheses in compound conditions (Rule 12.1).
   - Single point of exit per function (`return rc;` at end, Rule 15.5); compound `{}` blocks on every branch/loop (Rule 15.6); final `else` on every `if ... else if` chain (Rule 15.7); every `switch` has `break;` per case + `default:` (Rule 16.3/16.4).
   - No leading-underscore C identifiers (Rule 21.1/21.2).
   - Documented narrow deviations only: `compiler.h` (Dir 4.3/Rule 1.2 attributes), `xtensa_asm.h` (inline asm), `esp8266_soc.h` (Rule 11.4 MMIO address cast), `esp8266_rom.h` (`ets_printf` Rule 17.1).
   - **ESP8266 IRAM safety**: ISRs, exception/context-switch code, and early boot MUST be `UC_IRAM_TEXT` and MUST NOT call `libgcc` helpers (e.g., `__builtin_ctz`) that could reside in flash IROM.
2. **Documentation Comments**:
   - Every `.h`/`.c` file: Doxygen `@file`, `@brief`, `@details`, and `@brief`/`@param`/`@return` on functions/macros/structs.
   - Every `.S`/`.ld` file: `@file`, `@brief`, `@details` header + step-by-step comments.
   - Every `CMakeLists.txt` and `.cmake`: `# @file`, `# @brief`, `# @details`, `# @param` header block.

---

## 4. Host Environment & Quick Verification Commands

- **Host OS**: macOS (Apple Silicon)
- **Installed**: `cmake` (`/opt/homebrew/bin/cmake`), `ninja` (`/opt/homebrew/bin/ninja`), `clang`, `python3`, `rustc`/`cargo`, `arm-none-eabi-gcc` (`/Applications/ArmGNUToolchain/15.3.rel1/arm-none-eabi/bin/arm-none-eabi-gcc`)
- **Not yet installed**: `xtensa-lx106-elf-gcc`, `esptool` (to be installed in `tools/.toolchains/` or `PATH`)

```bash
# 1. Verify CMake presets & host Ninja build (generates uc_autoconf.h + libuc_driver.a)
cmake --preset host-check && cmake --build --preset host-check

# 2. Strict C11 syntax check across ESP8266 headers, drivers, boards, and apps
clang -std=c11 -fsyntax-only -Wall -Wextra -Werror \
  -Iinclude -Ibuild/host-check/generated/include \
  -Iarch/xtensa/mach/esp8266/include -Idriver/gpio -Idriver/uart \
  -Iboards/esp8266/nodemcu \
  arch/xtensa/mach/esp8266/boot/soc_init.c \
  driver/core/device.c driver/gpio/esp8266_gpio.c driver/uart/esp8266_uart.c \
  boards/esp8266/nodemcu/board.c app/blinky/main.c app/uart_console/main.c

# 3. Build real ESP8266 firmware (once xtensa-lx106-elf-gcc is installed)
cmake --preset esp8266-nodemcu && cmake --build --preset esp8266-nodemcu
```
