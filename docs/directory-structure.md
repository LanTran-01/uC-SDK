# Repository Directory Structure

This document defines the canonical layout of `uC-SDK` and the placement rules for every file added in future phases.

## Complete Tree

```text
uC-SDK/
├── .gitignore                      # Ignores build/* (except build/README.md), Cargo targets, binaries
├── README.md                       # Project overview & quick navigation
├── CMakeLists.txt                  # (Phase 2) Root CMake entry point
├── CMakePresets.json               # (Phase 2) Named configure/build presets per board & app
│
├── arch/                           # CPU architectures & SoC silicon support (Linux-style)
│   ├── arm/                        # ARM architecture (future Cortex-M targets)
│   │   ├── include/                # ARM core private headers
│   │   ├── core/                   # Fault handlers, PendSV/SVC context switch
│   │   └── mach/                   # SoC directories (e.g., stm32f4/, rp2040/)
│   ├── riscv/                      # Reserved for future RISC-V targets
│   └── xtensa/                     # Xtensa ISA (primary initial architecture)
│       ├── include/                # Xtensa special registers, barriers, section macros
│       ├── core/                   # CPU core assembly & context switch
│       │   ├── lx106/              # LX106 core (Call0 ABI) for ESP8266
│       │   └── lx6/                # Placeholder for future ESP32 (Windowed ABI) porting
│       └── mach/
│           └── esp8266/            # ESP8266 SoC implementation
│               ├── boot/           # crt0, call_user_start, flash cache init
│               ├── include/        # MMIO register maps & Boot ROM declarations
│               └── ld/             # Linker scripts (ROM symbols, 4MB flash layout)
│
├── boards/                         # PCB / dev-kit definitions
│   └── esp8266/
│       ├── nodemcu/                # NodeMCU v2/v3 (ESP-12E/F, 4MB flash, 26 MHz XTAL)
│       └── wemos_d1_mini/          # Wemos / LOLIN D1 Mini (ESP-12F, 4MB flash, 26 MHz XTAL)
│
├── driver/                         # Peripheral & device driver subsystems
│   ├── core/                       # Device registry, ops dispatch helpers
│   ├── gpio/                       # GPIO drivers (e.g., esp8266_gpio.c)
│   ├── uart/                       # UART drivers (e.g., esp8266_uart.c)
│   ├── timer/                      # Hardware timers & tick sources (e.g., esp8266_frc.c)
│   ├── spi/                        # SPI/HSPI master drivers
│   ├── i2c/                        # Software/hardware I2C drivers
│   ├── flash/                      # SPI NOR flash drivers
│   └── net/                        # Network interface & future Wi-Fi glue
│
├── include/                        # Public SDK headers (#include <uc/...>)
│   └── uc/
│       ├── arch/                   # Portable CPU/IRQ/section/context contracts
│       ├── driver/                 # Portable driver APIs (gpio.h, uart.h, timer.h, ...)
│       ├── rtos/                   # Portable OSAL APIs (task.h, mutex.h, queue.h, ...)
│       └── sys/                    # Common types, errno.h, logging, ringbuf, compiler macros
│
├── rtos/                           # Pluggable RTOS & OSAL layer
│   ├── osal/                       # Shared OSAL glue
│   ├── none/                       # Bare-metal backend (no scheduler, tick + critical sections)
│   ├── uc_rtos/                    # Custom preemptive RTOS built from scratch
│   └── port/
│       └── freertos/               # Future FreeRTOS adapter
│
├── rust/                           # CMake-integrated Rust workspace (no_std)
│   └── crates/
│       ├── uc-sys/                 # Unsafe FFI bindings to include/uc/
│       ├── uc-hal/                 # Safe Rust HAL wrappers (embedded-hal compatible)
│       ├── uc-rtos/                # Safe Rust RTOS task/sync wrappers
│       └── uc-app-rt/              # Panic handler, entry glue, staticlib exports
│
├── app/                            # Selectable firmware applications (-DUC_APP=<name>)
│   ├── blinky/                     # Bare-metal GPIO LED blink
│   ├── uart_console/               # UART0 echo / debug shell
│   ├── rtos_demo/                  # Multi-tasking demo using rtos/uc_rtos/
│   └── rust_blinky/                # Rust-written firmware app linked into uC-SDK
│
├── cmake/                          # Reusable CMake build infrastructure
│   ├── toolchains/                 # Cross-compiler toolchain definitions
│   └── modules/                    # Config header gen, image packing, Cargo integration
│
├── tools/                          # Python developer CLI & automation scripts
│   ├── cli/                        # Unified CLI (uc.py)
│   ├── toolchain/                  # Toolchain verification & install helpers
│   ├── image/                      # ESP8266 .elf -> .bin packer (0x00000 / 0x10000)
│   └── flash/                      # esptool flashing & serial monitor wrappers
│
├── vendor/                         # Future isolated third-party libs & Wi-Fi binary blobs
│
├── build/                          # Gitignored CMake + Ninja output directory
│   └── README.md                   # Tracked explanation of build artifact layout
│
└── docs/                           # Architecture, hardware, build, and porting documentation
```

---

## Placement Quick-Reference ("Where Does This File Go?")

| If you are adding... | Put it in... |
|---|---|
| A public header used by apps or multiple modules | `include/uc/<area>/<name>.h` |
| An ESP8266 MMIO register header or ROM address table | `arch/xtensa/mach/esp8266/include/` |
| An ESP8266 linker script | `arch/xtensa/mach/esp8266/ld/` |
| Xtensa LX106 assembly (vectors, IRQ disable, context switch) | `arch/xtensa/core/lx106/` |
| An ESP8266 UART or GPIO driver implementation | `driver/uart/` or `driver/gpio/` |
| A board pinout (e.g., NodeMCU LED pin, flash size) | `boards/esp8266/nodemcu/` |
| A custom RTOS scheduler or queue implementation | `rtos/uc_rtos/` |
| A CMake cross-toolchain file or helper macro | `cmake/toolchains/` or `cmake/modules/` |
| A firmware packaging or flashing script | `tools/image/` or `tools/flash/` |
| A Rust wrapper crate or FFI binding | `rust/crates/<crate>/` |
| A new firmware example or user app | `app/<app_name>/` |
| A proprietary Wi-Fi blob or external C library | `vendor/<name>/` |
