# `vendor/` — Optional Third-Party & Binary Blob Integrations

Reserved for future optional external components kept strictly isolated from the clean bare-metal core:

- Espressif ESP8266 binary Wi-Fi / PHY / RF blobs (`libphy`, `libnet80211`, `libpp`, `libwpa`) when Wi-Fi support is added in a later phase.
- Optional third-party stacks (e.g., lwIP, FreeRTOS sources) fetched via submodules or CMake `FetchContent`.

Nothing in the bare-metal core (`arch/`, `driver/gpio`, `driver/uart`, `rtos/uc_rtos`) is allowed to depend on `vendor/`.
