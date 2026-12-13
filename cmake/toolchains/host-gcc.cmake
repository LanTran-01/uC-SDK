# =============================================================================
# @file    host-gcc.cmake
# @brief   Native host C compiler toolchain for build checks & host unit tests.
# @details Used by the `host-check` CMake preset to validate Ninja generation,
#          `uc_autoconf.h` templating, and portable C modules on macOS/Linux.
# =============================================================================

find_program(CMAKE_C_COMPILER NAMES clang gcc cc)
if(NOT CMAKE_C_COMPILER)
    message(FATAL_ERROR "No native host C compiler (clang/gcc/cc) found in PATH.")
endif()
