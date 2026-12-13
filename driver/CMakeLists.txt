# Peripheral & Device Driver Subsystems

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
    C_EXTENSIONS ON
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
