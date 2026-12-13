# `uC-SDK` Documentation Index

This documentation defines the architecture, conventions, build system, hardware bring-up plan, and phased roadmap for **uC-SDK** before any implementation code is written.

## Documents

| Document | Purpose |
|---|---|
| [architecture.md](architecture.md) | Layered system design, dependency rules, memory/boot boundaries, and architectural decisions |
| [directory-structure.md](directory-structure.md) | Complete annotated repository layout and file placement rules |
| [build-system.md](build-system.md) | CMake + Ninja build architecture, toolchains, presets, `uc_autoconf.h`, and `tools/` CLI |
| [esp8266-bringup.md](esp8266-bringup.md) | ESP8266 (Xtensa LX106) memory map, direct ROM boot flow, linker sections, and hardware bring-up guide |
| [driver-model.md](driver-model.md) | Public `include/uc/driver/` APIs, Linux-style `driver/` subsystems, and `arch/` register separation |
| [rtos-design.md](rtos-design.md) | Pluggable OSAL (`none`, `uc_rtos`, optional `freertos`) and architecture context-switch contract |
| [rust-porting.md](rust-porting.md) | Cargo workspace in `rust/`, FFI (`uc-sys`), safe `no_std` wrappers, and Xtensa vs ARM toolchains |
| [roadmap.md](roadmap.md) | Phased implementation milestones from skeleton to ESP8266, RTOS, Rust, ARM, and optional Wi-Fi |
