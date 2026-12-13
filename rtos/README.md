# `rtos/` — RTOS & OS Abstraction Layer

Provides a pluggable OS layer selected at CMake configure time (`-DUC_RTOS=<backend>`).

## Backends

- `osal/` — Shared OSAL dispatch/common utilities implementing `include/uc/rtos/`.
- `none/` — Bare-metal backend (no preemptive threads; provides tick/delay/critical-section primitives for early bring-up).
- `uc_rtos/` — Custom minimal preemptive RTOS built from scratch for `uC-SDK`, delegating context switch to `arch/<isa>/`.
- `port/freertos/` — Reserved adapter for optional third-party FreeRTOS integration (also useful if integrating ESP8266 Wi-Fi blobs later).

See `docs/rtos-design.md` for architecture and context-switch contracts.
