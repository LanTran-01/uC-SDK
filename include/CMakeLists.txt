# Public SDK Headers (include/uc/... + generated uc_autoconf.h)

add_library(uc_headers INTERFACE)

target_include_directories(uc_headers
    INTERFACE
        "${CMAKE_CURRENT_SOURCE_DIR}"
        "${UC_GENERATED_INCLUDE_DIR}"
)
