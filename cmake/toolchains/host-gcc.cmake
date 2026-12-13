# Native Host Compiler Toolchain (for build-system checks & host unit tests)

find_program(CMAKE_C_COMPILER NAMES clang gcc cc)
if(NOT CMAKE_C_COMPILER)
    message(FATAL_ERROR "No native host C compiler (clang/gcc/cc) found in PATH.")
endif()
