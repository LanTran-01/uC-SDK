# ESP8266 Bare-Metal Bring-Up Design

This document specifies the hardware memory map, direct ROM boot flow, linker section strategy, and peripheral bring-up sequence for `arch/xtensa/mach/esp8266/`.

## 1. Target Hardware Baseline

- **SoC**: Espressif ESP8266EX (Xtensa Diamond Standard 106Micro / LX106, Call0 ABI, little-endian, 32-bit, no hardware FPU).
- **Clock**: 80 MHz default (optional 160 MHz via DPORT register), 26 MHz external crystal on standard modules.
- **Reference Boards**: 4 MB SPI Flash ESP-12E / ESP-12F boards (`boards/esp8266/nodemcu/`, `boards/esp8266/wemos_d1_mini/`).
- **Boot Strategy**: Direct ESP8266 ROM Boot (v1 image format, no 2nd-stage bootloader initially).

---

## 2. ESP8266 Memory Map (Key Regions)

| Region | Address Range | Size | Purpose & Constraints |
|---|---|---|---|
| **DRAM (`dram0_0_seg`)** | `0x3FFE8000` – `0x3FFFFFFF` | ~96 KB (~80 KB usable) | `.data`, `.bss`, `.rodata` (fast byte-accessible RAM), stacks, heap. Top region used by ROM stack during boot (`~0x3FFFC000+`). |
| **MMIO Peripherals (`dport` / `periph`)** | `0x3FF00000` – `0x3FF0FFFF` (DPORT) & `0x60000000` – `0x60001FFF` (UART/SPI/GPIO/IOMUX/FRC/WDT/RTC) | Register space | All peripheral registers accessed via 32-bit aligned `volatile uint32_t *`. |
| **Boot ROM (`rom`)** | `0x40000000` – `0x4000FFFF` | 64 KB | Mask ROM with bootloader, SPI flash read routines, `ets_printf`, `ets_delay_us`, `Cache_Read_Enable`, `ets_isr_attach`, etc. |
| **IRAM (`iram1_0_seg`)** | `0x40100000` – `0x40107FFF` | 32 KB (usable when 32 KB cache enabled; up to 48 KB with 16 KB cache) | **32-bit aligned access only!** Exception vectors, reset entry (`call_user_start`), ISRs, RTOS context switch, flash-write critical code. |
| **IROM Flash Cache (`irom0_0_seg`)** | `0x40200000` – `0x402FFFFF` (1 MB mapped window, offset `0x40210000` for `0x10000.bin`) | Up to ~960 KB code window | Memory-mapped SPI flash via instruction cache (`Cache_Read_Enable`). Holds bulk SDK/driver/app `.irom0.text` code. **32-bit aligned reads only!** |

> **Critical LX106 Alignment Pitfall**: Both IRAM (`0x4010xxxx`) and flash-mapped IROM (`0x402xxxxx`) only support 32-bit word-aligned reads. Placing unaligned strings or byte arrays in IROM without 32-bit load helpers causes a `LoadStoreErrorCause` exception. Keep `.rodata` in DRAM initially (or add an explicit 32-bit flash-read helper later).

---

## 3. Direct ROM Boot Sequence (No 2nd-Stage Bootloader)

When ESP8266 resets with `GPIO15=LOW`, `GPIO0=HIGH`, `GPIO2=HIGH` (SPI Flash Boot mode):

```mermaid
flowchart TD
    RST["Hardware Reset"] --> ROM["Mask ROM Bootloader (0x40000000)\nLogs boot banner at 74880 baud on UART0"]
    ROM --> HDR["Reads v1 Image Header at Flash 0x00000\n(Magic 0xE9, segment count, flash mode/size, entry addr)"]
    HDR --> LOAD["Copies IRAM & DRAM segments from Flash 0x00000\ninto RAM (0x40100000 / 0x3FFE8000)"]
    LOAD --> ENTRY["Jumps to entry point: call_user_start()\n(must reside in IRAM)"]
    ENTRY --> CRT0["arch/xtensa/mach/esp8266/boot/crt0:\n1. Set stack pointer / VECBASE\n2. Zero .bss segment\n3. Enable IROM Flash Cache (Cache_Read_Enable)\n4. Disable or feed hardware WDT"]
    CRT0 --> BRD["board_early_init()\nConfigure clocks, UART0 console, LED pin"]
    BRD --> RTOS["uc_rtos_init() -> uc_app_main()"]
```

### Flash Image Layout (4 MB ESP-12E)

| Flash Offset | Binary File | Mapped Address | Contents |
|---|---|---|---|
| `0x00000` | `<app>-0x00000.bin` | IRAM (`0x40100000`) + DRAM (`0x3FFE8000`) | Boot header (`0xE9`), vectors, `call_user_start`, ISRs, `.data`, `.rodata` |
| `0x10000` | `<app>-0x10000.bin` | IROM (`0x40210000`) | Bulk flash-cached code (`.irom0.text`) |
| `0x3FC000` – `0x3FFFFF` | *(Reserved)* | — | Reserved for future RF cal / system params if Wi-Fi blobs are enabled later |

---

## 4. Linker Script Strategy (`arch/xtensa/mach/esp8266/ld/`)

We split linker definitions cleanly into two files:
1. **`esp8266.rom.ld`**: `PROVIDE(...)` symbol definitions for verified Mask ROM entry points (e.g., `Cache_Read_Enable`, `SPIRead`, `ets_delay_us`, `ets_wdt_disable`, `uart_div_modify`) so bare-metal bring-up can bootstrap cache & SPI flash safely, while allowing pure register-level replacements over time.
2. **`esp8266.flash.4m.ld`**:
   - Places `.vectors` and `.iram.text` / `.iram.literal` in `iram1_0_seg`.
   - Places `.text` / `.literal` of normal drivers/apps into `irom0_0_seg` (`0x40210000`) by default, keeping IRAM usage minimal.
   - Places `.data`, `.rodata`, `.bss` in `dram0_0_seg`, exporting `_bss_start`, `_bss_end`, `_heap_start`, `_stack_top`.
   - `ENTRY(call_user_start)`.

---

## 5. Interrupt & Exception Architecture

- Xtensa LX106 uses a relocatable vector base (`VECBASE` special register, aligned to `0x100` in IRAM).
- Hardware interrupts (Level 1) are routed via Xtensa `INTENABLE` / `INTERRUPT` special registers + ESP8266 DPORT IRQ mux (`0x3FF00004`):
  - `INUM_SLC`, `INUM_SPI`, `INUM_GPIO` (IRQ 4), `INUM_UART` (IRQ 5), `INUM_TIMER_FRC1` (IRQ 9), `INUM_SOFT` (IRQ 7 — ideal for RTOS yield/PendSV-equivalent!), `INUM_CCOUNT` (IRQ 6 — CPU cycle timer).
- **Watchdog note**: ESP8266 boots with the hardware watchdog enabled (~1.6 s timeout). Early `crt0` must either cleanly disable it during bring-up or explicitly service it via a dedicated WDT driver.

---

## 6. ESP8266 Bring-Up Verification Sequence

1. **Stage 0 (Toolchain & Flash Check)**: Confirm `xtensa-lx106-elf-gcc` compiles a minimal IRAM entry and `esptool` reads chip ID (`esptool chip_id`).
2. **Stage 1 (Heartbeat Blinky)**: Toggle GPIO2 (active-low LED on NodeMCU / Wemos D1 Mini) using raw IOMUX + GPIO registers + `CCOUNT` busy-wait delay, booted via direct ROM boot.
3. **Stage 2 (UART0 Console)**: Initialize UART0 divisor (`80 MHz / baud`) and TX FIFO registers; print boot banner at `115200` baud (remember ROM boot messages appear at `74880` baud on 26 MHz crystal boards).
4. **Stage 3 (IROM Cache Execution)**: Call a function placed in `.irom0.text` (`0x40210000`) after enabling flash cache to verify multi-segment flashing (`0x00000` + `0x10000`).
5. **Stage 4 (Interrupts & FRC1 Timer)**: Install custom `VECBASE` in IRAM, enable FRC1 periodic timer IRQ (1 kHz system tick), and verify non-blocking delays and GPIO edge interrupts.
6. **Stage 5 (Custom RTOS)**: Wire `INUM_SOFT` + FRC1 tick into `arch/xtensa/core/lx106/` context switch to run `app/rtos_demo/`.
