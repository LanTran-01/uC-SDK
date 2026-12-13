# =============================================================================
# @file    include/CMakeLists.txt
# @brief   Exports public SDK headers (`include/uc/...`) and `uc_autoconf.h`.
# @details Defines the `uc_headers` INTERFACE target consumed by every layer
#          (`arch/`, `driver/`, `rtos/`, `boards/`, `app/`).
# =============================================================================

add_library(uc_headers INTERFACE)

target_include_directories(uc_headers
    INTERFACE
        "${CMAKE_CURRENT_SOURCE_DIR}"
        "${UC_GENERATED_INCLUDE_DIR}"
)
