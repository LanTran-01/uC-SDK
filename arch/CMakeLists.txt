# Architecture Dispatch

if(UC_ARCH STREQUAL "xtensa")
    add_subdirectory(xtensa)
elseif(UC_ARCH STREQUAL "host")
    # Minimal host targets so host-check builds verify CMake + Ninja + driver/core
    add_library(uc_soc_headers INTERFACE)
    add_library(uc_arch INTERFACE)
    target_link_libraries(uc_arch INTERFACE uc_headers)
    add_library(uc_arch_startup INTERFACE)
else()
    message(FATAL_ERROR "Architecture '${UC_ARCH}' is not yet implemented in arch/CMakeLists.txt.")
endif()
