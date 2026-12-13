# `rust/` — Rust Porting & `no_std` Workspace

CMake-integrated Cargo workspace enabling gradual Rust adoption on top of `uC-SDK`.

## Planned Crates (`rust/crates/`)

- `uc-sys/` — Raw `unsafe` FFI bindings generated/maintained against `include/uc/`.
- `uc-hal/` — Safe, idiomatic `no_std` Rust HAL wrappers (`embedded-hal` compatible) over `uc-sys`.
- `uc-rtos/` — Safe Rust wrappers for tasks, queues, mutexes, and timers from `include/uc/rtos/`.
- `uc-app-rt/` — Panic handler, entry glue (`#[uc_main]`), and staticlib bridge into CMake/Ninja firmware links.

See `docs/rust-porting.md` for ARM vs ESP8266 (Xtensa) toolchain details and CMake-Cargo integration.
