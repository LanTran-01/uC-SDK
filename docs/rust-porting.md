# Rust Porting & Integration Design (`rust/`)

## 1. Goals

`uC-SDK` treats Rust as a first-class, incrementally adoptable citizen alongside C:
- Keep the CMake + Ninja build as the **single build orchestrator** for mixed C/Rust firmware.
- Allow writing applications (`app/rust_blinky/`) and portable drivers in safe `no_std` Rust while reusing the verified C `arch/`, `driver/`, and `rtos/` layers.
- Support both **ARM Cortex-M** (native upstream `rustc`) and **ESP8266 / Xtensa LX106** (via the Espressif LLVM/Rust Xtensa toolchain) cleanly.

---

## 2. Cargo Workspace Layout (`rust/`)

```text
rust/
├── Cargo.toml                 # (Phase 6) Workspace root
├── .cargo/config.toml         # Target runner / build-std defaults
└── crates/
    ├── uc-sys/                # Unsafe extern "C" FFI bindings matching include/uc/
    ├── uc-hal/                # Safe no_std wrappers + embedded-hal traits over uc-sys
    ├── uc-rtos/               # Safe wrappers for tasks, queues, mutexes, delays
    └── uc-app-rt/             # #[panic_handler], C-callable uc_rust_app_main(), staticlib glue
```

### Crate Responsibilities

- **`uc-sys`**:
  - `#![no_std]` crate exposing raw `extern "C"` declarations for `include/uc/driver/*`, `include/uc/rtos/*`, and `include/uc/sys/*`.
  - Reads `UC_AUTOCONF_H` (passed by CMake) so feature flags match the active C build configuration.
- **`uc-hal`**:
  - Wraps raw pointers and integer error codes (`-UC_E*`) into idiomatic `Result<T, UcError>` and typed peripherals (`GpioPin<Output>`, `Uart`, `Timer`).
  - Implements standard `embedded-hal` 1.0 traits (`OutputPin`, `InputPin`, `DelayNs`, `embedded_io::Write`) so the wider Rust embedded driver ecosystem (sensors, displays) can run on `uC-SDK`.
- **`uc-rtos`**:
  - Safe abstractions for `uc_rtos` (`Task`, `Mutex<T>`, `Queue<T, N>`, `delay_ms`) with RAII lock guards.
- **`uc-app-rt`**:
  - Provides `#[panic_handler]` (logging via `uc_log` / UART and halting cleanly) and exposes `#[no_mangle] pub extern "C" fn uc_app_main()` (or calls a Rust entry function from C startup).

---

## 3. CMake + Cargo Integration Flow

When configured with `-DUC_ENABLE_RUST=ON`:

```mermaid
flowchart LR
    CMAKE["CMake Configure\nMaps UC_ARCH -> Rust target triple"]
    CARGO["Custom Ninja Target\ncargo build --release --target <triple>"]
    STATICLIB["libuc_rust_app.a\n(crate-type = staticlib)"]
    LINK["xtensa-lx106-elf-gcc / arm-none-eabi-gcc\nLinks uc_arch + uc_driver + uc_rtos + libuc_rust_app.a"]
    FW["build/<preset>/firmware/<app>.elf & .bin"]

    CMAKE --> CARGO
    CARGO --> STATICLIB
    STATICLIB --> LINK
    LINK --> FW
```

- CMake passes `UC_INCLUDE_DIR`, `UC_AUTOCONF_DIR`, and `CARGO_TARGET_DIR` (inside `build/<preset>/rust/` so `rust/target/` stays clean) into Cargo.
- Cargo outputs a single `staticlib` (`.a`) built with `panic = "abort"`, `opt-level = "s"` / `"z"`, and LTO where supported.
- The C cross-linker performs the final ELF link using the exact same `arch/<isa>/mach/<soc>/ld/` linker script and post-build `.bin` image pipeline as pure C apps.

---

## 4. Toolchain Matrix: ARM vs ESP8266 (Xtensa)

| Target | Rust Target Triple | Toolchain Required | Notes |
|---|---|---|---|
| **ARM Cortex-M0/M0+** | `thumbv6m-none-eabi` | Standard `rustup` | Supported out-of-the-box by upstream `rustc` |
| **ARM Cortex-M4/M4F** | `thumbv7em-none-eabi(hf)` | Standard `rustup` | Supported out-of-the-box by upstream `rustc` |
| **RISC-V (future)** | `riscv32imc-unknown-none-elf` | Standard `rustup` | Supported out-of-the-box by upstream `rustc` |
| **ESP8266 (Xtensa LX106)** | `xtensa-esp8266-none-elf` | Espressif `rustc` fork (`espup` / `+esp`) + `-Z build-std=core` | Upstream LLVM does not ship Xtensa backend yet; `tools/toolchain/` will check/guide `+esp` toolchain setup |

> **Important Section Placement for Rust on ESP8266**: By default, Rust places functions in `.text.<symbol>`. Our ESP8266 linker script maps Rust `.text.*` into `irom0_0_seg` (flash cache) while allowing `#[link_section = ".iram.text"]` for any Rust code invoked from an ISR.

---

## 5. Phased Rust Rollout

1. **Stage A (Host & ARM Verification)**: Validate `uc-sys` FFI layout tests on host (`x86_64`/`aarch64`) and link `uc-hal` cleanly on `arm-none-eabi` (already installed locally).
2. **Stage B (ESP8266 Mixed C+Rust Blinky)**: Compile `app/rust_blinky` using `+esp` (`xtensa-esp8266-none-elf`), link `libuc_rust_app.a` with C `arch/xtensa/mach/esp8266/` and `driver/gpio/`, and flash to NodeMCU.
3. **Stage C (Rust Drivers & RTOS Apps)**: Use `embedded-hal` traits from `uc-hal` and safe task wrappers from `uc-rtos` to write portable drivers/apps in Rust.
