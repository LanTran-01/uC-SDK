# =============================================================================
# @file    boards/esp8266/nodemcu/board.cmake
# @brief   Hardware target metadata for NodeMCU v2 / v3 (ESP-12E / ESP-12F).
# @details Loaded by `uc_config.cmake` to set ISA, CPU core, SoC, crystal
#          frequency, and 4 MB SPI flash packaging defaults.
# =============================================================================

set(UC_ARCH          "xtensa")
set(UC_CPU           "lx106")
set(UC_SOC           "esp8266")
set(UC_XTAL_FREQ_MHZ 26)
set(UC_FLASH_SIZE_MB 4)
set(UC_FLASH_MODE    "dio")
