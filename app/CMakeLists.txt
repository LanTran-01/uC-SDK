# =============================================================================
# @file    app/CMakeLists.txt
# @brief   Selects and builds the active firmware application (`UC_APP`).
# @param   UC_APP  Subdirectory name under `app/` (e.g. blinky, uart_console).
# =============================================================================

set(_app_dir "${CMAKE_CURRENT_SOURCE_DIR}/${UC_APP}")
if(NOT EXISTS "${_app_dir}/CMakeLists.txt")
    message(FATAL_ERROR
        "Application '${UC_APP}' not found (expected ${_app_dir}/CMakeLists.txt).\n"
        "Available applications: blinky, uart_console"
    )
endif()

add_subdirectory("${UC_APP}")
