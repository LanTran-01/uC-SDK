# Selectable Application Entry Point (-DUC_APP=<name>)

set(_app_dir "${CMAKE_CURRENT_SOURCE_DIR}/${UC_APP}")
if(NOT EXISTS "${_app_dir}/CMakeLists.txt")
    message(FATAL_ERROR
        "Application '${UC_APP}' not found (expected ${_app_dir}/CMakeLists.txt).\n"
        "Available applications: blinky, uart_console"
    )
endif()

add_subdirectory("${UC_APP}")
