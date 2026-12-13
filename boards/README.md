# `boards/` — Board Support Definitions

Board-level hardware descriptions separated from silicon (`arch/<isa>/mach/<soc>/`) and application logic (`app/`).

## Layout

- `boards/esp8266/nodemcu/` — NodeMCU v2/v3 (ESP-12E/F, 4MB QIO/DIO flash, 26 MHz crystal, GPIO2/GPIO16 LEDs, UART0 console).
- `boards/esp8266/wemos_d1_mini/` — Wemos / LOLIN D1 Mini (ESP-12F, 4MB flash, 26 MHz crystal, GPIO2 active-low LED).

## What Belongs in a Board Folder

- Board CMake configuration fragment (SoC selection, flash size/mode, crystal frequency, default baud rate).
- Board pinout header (`board.h`) mapping logical roles (`BOARD_LED_PIN`, `BOARD_CONSOLE_UART`, I2C/SPI pins) to SoC pins.
- Optional early board init hook (`board_init()`).
