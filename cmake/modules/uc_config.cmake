# =============================================================================
# @file    uc_config.cmake
# @brief   Board discovery, SDK feature flags, and `uc_autoconf.h` generator.
# @details Loads hardware defaults from `boards/<UC_BOARD>/board.cmake`,
#          validates user cache selections, and renders the generated header at
#          `build/<preset>/generated/include/uc/uc_autoconf.h`.
#
# @param   UC_BOARD       Board path under boards/ (e.g. esp8266/nodemcu) or 'host'
# @param   UC_APP         Application directory under app/ (e.g. blinky)
# @param   UC_RTOS        RTOS backend: none | uc_rtos | freertos
# @param   UC_DRV_GPIO    ON/OFF toggle for GPIO subsystem
# @param   UC_DRV_UART    ON/OFF toggle for UART subsystem
# @param   UC_ENABLE_RUST ON/OFF toggle for Rust Cargo workspace integration
# =============================================================================

# Primary user-configurable CMake cache variables
set(UC_BOARD "esp8266/nodemcu" CACHE STRING "Target board path under boards/ (or 'host')")
set(UC_APP   "blinky"          CACHE STRING "Application name under app/")
set(UC_RTOS  "none"            CACHE STRING "RTOS backend: none | uc_rtos | freertos")
set(UC_LOG_LEVEL "3"           CACHE STRING "Log verbosity level (0=off .. 4=debug)")

option(UC_DRV_GPIO    "Enable GPIO driver subsystem"  ON)
option(UC_DRV_UART    "Enable UART driver subsystem"  ON)
option(UC_DRV_TIMER   "Enable Timer driver subsystem" OFF)
option(UC_DRV_SPI     "Enable SPI driver subsystem"   OFF)
option(UC_DRV_I2C     "Enable I2C driver subsystem"   OFF)
option(UC_ENABLE_RUST "Enable Cargo/Rust workspace integration" OFF)

# Step 1: Resolve target architecture, CPU core, and SoC from board metadata
if(UC_BOARD STREQUAL "host")
    set(UC_ARCH "host")
    set(UC_CPU  "host")
    set(UC_SOC  "host")
    set(UC_XTAL_FREQ_MHZ 0)
    set(UC_FLASH_SIZE_MB 0)
    set(UC_FLASH_MODE    "none")
else()
    set(UC_BOARD_DIR "${CMAKE_SOURCE_DIR}/boards/${UC_BOARD}")
    set(_board_cmake "${UC_BOARD_DIR}/board.cmake")
    if(NOT EXISTS "${_board_cmake}")
        message(FATAL_ERROR
            "Board '${UC_BOARD}' not found (expected ${_board_cmake}).\n"
            "Available ESP8266 boards: esp8266/nodemcu, esp8266/wemos_d1_mini"
        )
    endif()
    include("${_board_cmake}")
endif()

# Step 2: Derive 0/1 feature macros for uc_autoconf.h
set(CONFIG_UC_ARCH_XTENSA 0)
set(CONFIG_UC_ARCH_ARM    0)
set(CONFIG_UC_ARCH_HOST   0)
set(CONFIG_UC_SOC_ESP8266 0)

if(UC_ARCH STREQUAL "xtensa")
    set(CONFIG_UC_ARCH_XTENSA 1)
elseif(UC_ARCH STREQUAL "arm")
    set(CONFIG_UC_ARCH_ARM 1)
elseif(UC_ARCH STREQUAL "host")
    set(CONFIG_UC_ARCH_HOST 1)
endif()

if(UC_SOC STREQUAL "esp8266")
    set(CONFIG_UC_SOC_ESP8266 1)
endif()

set(CONFIG_UC_RTOS_NONE     0)
set(CONFIG_UC_RTOS_UC_RTOS  0)
set(CONFIG_UC_RTOS_FREERTOS 0)
if(UC_RTOS STREQUAL "none")
    set(CONFIG_UC_RTOS_NONE 1)
elseif(UC_RTOS STREQUAL "uc_rtos")
    set(CONFIG_UC_RTOS_UC_RTOS 1)
elseif(UC_RTOS STREQUAL "freertos")
    set(CONFIG_UC_RTOS_FREERTOS 1)
else()
    message(FATAL_ERROR "Invalid UC_RTOS='${UC_RTOS}'. Expected: none, uc_rtos, or freertos.")
endif()

set(CONFIG_UC_DRV_GPIO    ${UC_DRV_GPIO})
set(CONFIG_UC_DRV_UART    ${UC_DRV_UART})
set(CONFIG_UC_DRV_TIMER   ${UC_DRV_TIMER})
set(CONFIG_UC_DRV_SPI     ${UC_DRV_SPI})
set(CONFIG_UC_DRV_I2C     ${UC_DRV_I2C})
set(CONFIG_UC_ENABLE_RUST ${UC_ENABLE_RUST})
set(CONFIG_UC_LOG_LEVEL   ${UC_LOG_LEVEL})

# Step 3: Render generated configuration header into active build directory
set(UC_GENERATED_INCLUDE_DIR "${CMAKE_BINARY_DIR}/generated/include")
file(MAKE_DIRECTORY "${UC_GENERATED_INCLUDE_DIR}/uc")

configure_file(
    "${CMAKE_SOURCE_DIR}/cmake/modules/uc_autoconf.h.in"
    "${UC_GENERATED_INCLUDE_DIR}/uc/uc_autoconf.h"
    @ONLY
)

message(STATUS "=== uC-SDK Configuration ===")
message(STATUS "  Board  : ${UC_BOARD} (arch=${UC_ARCH}, cpu=${UC_CPU}, soc=${UC_SOC})")
message(STATUS "  App    : ${UC_APP}")
message(STATUS "  RTOS   : ${UC_RTOS}")
message(STATUS "  Drivers: GPIO=${UC_DRV_GPIO} UART=${UC_DRV_UART} TIMER=${UC_DRV_TIMER}")
message(STATUS "  Rust   : ${UC_ENABLE_RUST}")
