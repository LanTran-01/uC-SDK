# uC-SDK Implementation Roadmap

This roadmap breaks `uC-SDK` into incremental, verifiable milestones. Each phase produces a testable artifact before moving to the next.

```mermaid
flowchart LR
    P1["Phase 1\nDocs & Starter Tree\n(Current)"] --> P2["Phase 2\nCMake + Ninja\n& Toolchain CLI"]
    P2 --> P3["Phase 3\nESP8266 Boot\nBlinky & UART0"]
    P3 --> P4["Phase 4\nCore Drivers\nTimer, IRQ, SPI, I2C"]
    P4 --> P5["Phase 5\nCustom RTOS\nrtos/uc_rtos"]
    P5 --> P6["Phase 6\nRust Porting\nrust/ Workspace"]
    P6 --> P7["Phase 7\nARM Port &\nOptional Wi-Fi Blobs"]
```

---

## Phase 1 — Documentation & Starter Architecture *(Complete)*
- [x] Finalize architectural decisions (ADRs) across `arch`, `boards`, `driver`, `include`, `rtos`, `rust`, `app`, `cmake`, `tools`, `vendor`, `build`.
- [x] Create canonical directory tree, `.gitignore`, and per-folder ownership `README.md` guides.
- [x] Write modular architecture, build-system, ESP8266 bring-up, driver, RTOS, and Rust design docs.

## Phase 2 — CMake + Ninja Skeleton & `tools/` CLI
- [ ] Add `cmake/toolchains/xtensa-lx106-elf.cmake`, `arm-none-eabi.cmake`, and `host-gcc.cmake`.
- [ ] Add root `CMakeLists.txt`, `CMakePresets.json`, and `uc_autoconf.h` generator in `cmake/modules/`.
- [ ] Implement `tools/toolchain/` doctor & setup helper (check/install `xtensa-lx106-elf-gcc`, `esptool`).
- [ ] Implement `tools/cli/uc.py` (`doctor`, `build`, `size`, `flash`, `monitor`) and `tools/image/` ESP8266 v1 `.elf` -> `.bin` packer.
- [ ] **Exit Criteria**: `uc.py doctor` passes; CMake + Ninja configures cleanly for `esp8266-nodemcu`.

## Phase 3 — ESP8266 Bare-Metal Bring-Up (`app/blinky` & `app/uart_console`)
- [ ] Author `include/uc/sys/` (`types.h`, `errno.h`, `compiler.h`), `include/uc/arch/`, and `include/uc/driver/` (`gpio.h`, `uart.h`).
- [ ] Author `arch/xtensa/mach/esp8266/ld/` (`esp8266.rom.ld`, `esp8266.flash.4m.ld`) and `boot/crt0.S` (`call_user_start`, `.bss` zero, IROM cache enable).
- [ ] Add ESP8266 MMIO register headers (`dport`, `gpio`, `iomux`, `uart`, `wdt`) and `boards/esp8266/nodemcu/`.
- [ ] Implement `driver/gpio/esp8266_gpio.c` and `driver/uart/esp8266_uart.c` with `rtos/none/`.
- [ ] **Exit Criteria**: Flash `blinky` and `uart_console` to an ESP-12E board; observe LED blink and interactive UART0 output at 115200 baud.

## Phase 4 — Interrupts, Timers & Bus Drivers
- [ ] Implement `arch/xtensa/core/lx106/` exception/IRQ vector table (`VECBASE` in IRAM) and DPORT IRQ dispatcher.
- [ ] Implement `driver/timer/esp8266_frc.c` (1 kHz system tick + microsecond delays).
- [ ] Implement `driver/spi/esp8266_hspi.c`, `driver/i2c/i2c_bitbang.c`, and `driver/flash/esp8266_flash.c`.
- [ ] Add GPIO edge interrupts and non-blocking buffered UART RX.
- [ ] **Exit Criteria**: Hardware timer IRQ drives periodic tasks; SPI/I2C bus probe succeeds on hardware.

## Phase 5 — Custom Preemptive RTOS (`rtos/uc_rtos/`)
- [ ] Define full OSAL headers in `include/uc/rtos/` (`task.h`, `mutex.h`, `sem.h`, `queue.h`, `time.h`).
- [ ] Implement LX106 Call0 ABI context switch (`arch/xtensa/core/lx106/context.S`) via `INUM_SOFT` + FRC1 tick.
- [ ] Implement priority bitmap scheduler, static TCB/stack creation, mutexes, semaphores, and message queues in `rtos/uc_rtos/`.
- [ ] Build & verify `app/rtos_demo/` (multi-task LED + UART console + producer/consumer queue).
- [ ] **Exit Criteria**: Multiple preemptive tasks run concurrently on ESP8266 with verified stack high-water marks.

## Phase 6 — Rust Porting (`rust/` Workspace & `app/rust_blinky`)
- [ ] Add CMake Cargo integration module in `cmake/modules/`.
- [ ] Create `rust/Cargo.toml` workspace with `uc-sys`, `uc-hal` (`embedded-hal` 1.0), `uc-rtos`, and `uc-app-rt`.
- [ ] Validate `app/rust_blinky` linking `libuc_rust_app.a` into the CMake/Ninja firmware image.
- [ ] **Exit Criteria**: `no_std` Rust blinky/UART app builds via Ninja and runs on target hardware.

## Phase 7 — Multi-Arch Expansion & Optional Advanced Features
- [ ] Port `arch/arm/` (first Cortex-M target, e.g., STM32F4 or RP2040) reusing `driver/`, `rtos/uc_rtos/`, and `rust/` unchanged.
- [ ] Optional: Add Kconfig (`menuconfig`) frontend generating `uc_autoconf.h`.
- [ ] Optional: Add custom 2nd-stage OTA bootloader for ESP8266.
- [ ] Optional: Add isolated `vendor/` ESP8266 Wi-Fi/PHY binary blob + lwIP + `rtos/port/freertos/` integration behind `driver/net/`.
