# `app/` — Firmware Applications

Selectable firmware entry points built with `-DUC_APP=<name>`.

## Starter Applications

- `blinky/` — Minimal bare-metal LED blink verifying ESP8266 ROM boot, linker layout, GPIO, and busy-wait/timer delay.
- `uart_console/` — UART0 bring-up (74880 / 115200 baud) with interactive command echo.
- `rtos_demo/` — Multi-tasking demonstration exercising `rtos/uc_rtos/` (tasks, queues, software timers).
- `rust_blinky/` — Mixed C + Rust firmware linking a `no_std` Rust application crate via `rust/`.

Each app folder will provide its own `CMakeLists.txt` and application entry point (`uc_app_main()`).
