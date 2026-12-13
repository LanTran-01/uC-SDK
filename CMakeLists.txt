cmake_minimum_required(VERSION 3.24)

project(uC-SDK
    VERSION 0.1.0
    DESCRIPTION "Modular multi-architecture bare-metal & RTOS microcontroller SDK"
    LANGUAGES C ASM
)

# Always emit compile_commands.json for IDE/LSP navigation
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Guard against accidental in-source builds
if(CMAKE_SOURCE_DIR STREQUAL CMAKE_BINARY_DIR)
    message(FATAL_ERROR
        "In-source builds are disabled. Use a preset (e.g. 'cmake --preset esp8266-nodemcu') "
        "or pass '-B build/<name>'."
    )
endif()

list(APPEND CMAKE_MODULE_PATH "${CMAKE_SOURCE_DIR}/cmake/modules")

include(uc_config)
include(uc_firmware)

# Build SDK layers in strict bottom-up dependency order
add_subdirectory(include)
add_subdirectory(arch)
add_subdirectory(driver)
add_subdirectory(rtos)

# Umbrella SDK target linked by firmware applications
add_library(uc_sdk INTERFACE)

if(UC_BOARD STREQUAL "host")
    target_link_libraries(uc_sdk
        INTERFACE
            uc_driver
            uc_rtos
            uc_arch
            uc_headers
    )
else()
    add_subdirectory("${UC_BOARD_DIR}" "${CMAKE_BINARY_DIR}/board")

    target_link_libraries(uc_sdk
        INTERFACE
            uc_board
            uc_driver
            uc_rtos
            uc_arch
            uc_headers
    )

    add_subdirectory(app)
endif()
