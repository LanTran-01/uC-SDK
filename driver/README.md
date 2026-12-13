# `driver/` — Device & Peripheral Drivers

Linux-style subsystem organization implementing the portable driver APIs declared in `include/uc/driver/`.

## Subsystems

- `core/` — Common device registration, lightweight ops dispatch, error helpers, and bus primitives.
- `gpio/` — Digital I/O, pin multiplexing hooks, and pin interrupts.
- `uart/` — Serial console & buffered UART drivers.
- `timer/` — Hardware timers, microsecond delays, and RTOS tick sources.
- `spi/` — Master/slave SPI and HSPI bus drivers.
- `i2c/` — Bit-banged and hardware I2C controllers.
- `flash/` — External SPI NOR flash read/erase/write abstractions.
- `net/` — Network interface glue (future hook for optional ESP8266 Wi-Fi vendor blobs or lwIP).

See `docs/driver-model.md` for API and implementation rules.
