# =============================================================================
# @file    CMakeLists.txt
# @brief   Root CMake entry point for the uC-SDK firmware build system.
# @details Orchestrates Ninja builds in strict bottom-up dependency order:
#            1. uc_config.cmake  -> Validates board & generates uc_autoconf.h
#            2. include/         -> Exports public <uc/...> header interface
#            3. arch/            -> Compiles CPU core + SoC startup/vectors
#            4. driver/          -> Compiles enabled peripheral drivers
#            5. rtos/            -> Selects RTOS/OSAL backend
#            6. boards/<board>/  -> Compiles board pinouts & early init
#            7. uc_sdk           -> Umbrella INTERFACE target linking all layers
#            8. app/<UC_APP>/    -> Builds final ELF, MAP, size, and .bin image
#
# @param   UC_BOARD       Target board under boards/ (default: esp8266/nodemcu)
# @param   UC_APP         Application folder under app/ (default: blinky)
# @param   UC_RTOS        RTOS backend: none | uc_rtos | freertos (default: none)
# @note    Always configure out-of-tree via presets (e.g. cmake --preset esp8266-nodemcu).
# =============================================================================

cmake_minimum_required(VERSION 3.24)

project(uC-SDK
    VERSION 0.1.0
    DESCRIPTION "Modular multi-architecture bare-metal & RTOS microcontroller SDK"
    LANGUAGES C ASM
)

# Emit compile_commands.json in build/<preset>/ for IDE & clangd navigation
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Prevent accidental in-source builds that would pollute the source tree
if(CMAKE_SOURCE_DIR STREQUAL CMAKE_BINARY_DIR)
    message(FATAL_ERROR
        "In-source builds are disabled. Use a preset (e.g. 'cmake --preset esp8266-nodemcu') "
        "or pass '-B build/<name>'."
    )
endif()

# Register uC-SDK CMake helper modules
list(APPEND CMAKE_MODULE_PATH "${CMAKE_SOURCE_DIR}/cmake/modules")

include(uc_config)
include(uc_firmware)

# Step 1-4: Build core SDK libraries bottom-up
add_subdirectory(include)
add_subdirectory(arch)
add_subdirectory(driver)
add_subdirectory(rtos)

# Umbrella target consumed by firmware applications
add_library(uc_sdk INTERFACE)

if(UC_BOARD STREQUAL "host")
    # Host-check mode verifies CMake + Ninja + portable driver/core on native OS
    target_link_libraries(uc_sdk
        INTERFACE
            uc_driver
            uc_rtos
            uc_arch
            uc_headers
    )
else()
    # Step 5: Build selected board support package into build/<preset>/board/
    add_subdirectory("${UC_BOARD_DIR}" "${CMAKE_BINARY_DIR}/board")

    target_link_libraries(uc_sdk
        INTERFACE
            uc_board
            uc_driver
            uc_rtos
            uc_arch
            uc_headers
    )

    # Step 6: Build selected firmware application
    add_subdirectory(app)
endif()
