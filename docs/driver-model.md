# Driver & HAL Model (`include/` + `driver/` + `arch/`)

## 1. Design Philosophy

`uC-SDK` adopts a **Linux-inspired subsystem layout** scaled down for microcontrollers:
- **Public API contracts** live exclusively in `include/uc/driver/`.
- **Subsystem frameworks and SoC driver implementations** live in `driver/<subsystem>/`.
- **Silicon register maps and low-level IRQ/clock definitions** live in `arch/<isa>/mach/<soc>/include/`.

This keeps applications 100% portable across ESP8266, future ARM Cortex-M chips, and RISC-V MCUs while avoiding deep dynamic abstractions or heap allocation.

---

## 2. Three-Tier Separation

```mermaid
flowchart LR
    APP["app/blinky/\n#include <uc/driver/gpio.h>"]
    API["include/uc/driver/gpio.h\n(Portable API + struct uc_gpio_ops)"]
    DRV["driver/gpio/esp8266_gpio.c\n(Implements uc_gpio_ops for ESP8266)"]
    REG["arch/xtensa/mach/esp8266/include/\n(esp8266_gpio_regs.h, esp8266_iomux.h)"]

    APP --> API
    API -. implemented by .-> DRV
    DRV --> REG
```

### Why Lightweight Device + Ops Structs?

- **Multiple controller instances**: Easily supports UART0 + UART1, internal GPIO + external I2C GPIO expanders, or multiple SPI buses behind the same API.
- **Zero heap allocation**: All `struct uc_device` instances and `const struct uc_xxx_ops` tables are statically allocated at compile time (`static const`).
- **IRAM-safe**: Ops tables and non-ISR config routines stay out of critical IRAM; hot-path ISR callbacks are explicitly tagged with `UC_IRAM_TEXT`.
- **Optional direct fast-path**: For ultra-hot bit-banging paths (e.g., GPIO toggle), inline wrappers or direct pin helpers can be exposed when only one controller exists.

---

## 3. Core Device Abstraction (`driver/core/` & `include/uc/driver/device.h`)

Every driver exposes a uniform device descriptor:
- `const char *name` (e.g., `"uart0"`, `"gpio0"`, `"frc1"`)
- `const void *ops` (pointer to subsystem-specific `const struct uc_<subsys>_ops`)
- `void *priv` (pointer to driver-owned RAM state: ring buffers, baud rate, IRQ callbacks)
- `const void *cfg` (pointer to immutable board/SoC config: base MMIO address, IRQ number, pin map)

Lifecycle contract:
1. `init(dev)` — Configure clocks, pin mux, and reset peripheral state.
2. `deinit(dev)` — Quiesce interrupts and release pins/power.
3. Subsystem operations — e.g., `uart_write`, `uart_read`, `gpio_set_dir`, `gpio_write`, `timer_start`.

---

## 4. Planned Subsystems (`driver/`)

| Subsystem | Public Header | Initial ESP8266 Implementation | Notes |
|---|---|---|---|
| `driver/core/` | `include/uc/driver/device.h` | Generic registry & helpers | Zero-malloc static device table |
| `driver/gpio/` | `include/uc/driver/gpio.h` | `esp8266_gpio.c` | Handles GPIO0–15 (IOMUX + GPIO regs) and GPIO16 (RTC domain special case!) |
| `driver/uart/` | `include/uc/driver/uart.h` | `esp8266_uart.c` | UART0 full-duplex + UART1 TX-only debug port, optional RX ring buffer |
| `driver/timer/` | `include/uc/driver/timer.h` | `esp8266_frc.c` | FRC1 (23-bit countdown, IRQ-capable) & FRC2 (32-bit comparator), plus `CCOUNT` us delay |
| `driver/spi/` | `include/uc/driver/spi.h` | `esp8266_hspi.c` | HSPI (SPI1) master mode; SPI0 is shared with boot flash |
| `driver/i2c/` | `include/uc/driver/i2c.h` | `i2c_bitbang.c` | ESP8266 lacks a hardware I2C peripheral; portable bit-bang over `uc/driver/gpio.h` works on all MCUs |
| `driver/flash/` | `include/uc/driver/flash.h` | `esp8266_flash.c` | IRAM-resident SPI0 flash read/erase/program with flash cache safely suspended |
| `driver/net/` | `include/uc/driver/net.h` | *(Phase 7+)* | Abstract netdev interface for future `vendor/` ESP8266 Wi-Fi blobs or external Ethernet/Wi-Fi chips |

---

## 5. Rules for Adding a New Driver

1. Never include `<arch/...>` headers in `include/uc/driver/`.
2. Every public function returns `int` (`UC_OK` or negative `-UC_E*` error code) or a clearly documented value.
3. Any function callable from an interrupt handler must be documented as **ISR-safe** and marked `UC_IRAM_TEXT` on ESP8266.
4. Peripheral base addresses and pin numbers come from `arch/<isa>/mach/<soc>/include/` and `boards/<soc>/<board>/board.h`, never hardcoded inside portable driver logic.
5. Compilation is gated by `CONFIG_UC_DRV_<NAME>` from `uc_autoconf.h` so unused drivers cost zero flash/RAM.
