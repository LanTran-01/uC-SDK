# =============================================================================
# @file    driver/CMakeLists.txt
# @brief   Builds the `uc_driver` library from enabled driver subsystems.
# @details Always compiles the portable device registry (`core/device.c`) and
#          selectively adds SoC-specific peripheral drivers based on `UC_SOC`
#          and `UC_DRV_*` options.
#
# @param   UC_SOC       Active SoC name (e.g. esp8266).
# @param   UC_DRV_GPIO  Enable GPIO controller driver when ON.
# @param   UC_DRV_UART  Enable UART controller driver when ON.
# =============================================================================

set(_driver_sources
    core/device.c
)

set(_driver_public_includes "")

if(UC_SOC STREQUAL "esp8266")
    if(UC_DRV_GPIO)
        list(APPEND _driver_sources gpio/esp8266_gpio.c)
        list(APPEND _driver_public_includes "${CMAKE_CURRENT_SOURCE_DIR}/gpio")
    endif()
    if(UC_DRV_UART)
        list(APPEND _driver_sources uart/esp8266_uart.c)
        list(APPEND _driver_public_includes "${CMAKE_CURRENT_SOURCE_DIR}/uart")
    endif()
endif()

add_library(uc_driver STATIC ${_driver_sources})

set_target_properties(uc_driver PROPERTIES
    C_STANDARD 11
    C_STANDARD_REQUIRED ON
    C_EXTENSIONS OFF
)

if(_driver_public_includes)
    target_include_directories(uc_driver PUBLIC ${_driver_public_includes})
endif()

target_compile_options(uc_driver PRIVATE -Wall -Wextra -Werror)

target_link_libraries(uc_driver
    PUBLIC
        uc_headers
    PRIVATE
        uc_soc_headers
)
