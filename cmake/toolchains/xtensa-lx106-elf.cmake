# CMake Cross-Compilation Toolchain for ESP8266 (Xtensa LX106)

set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR xtensa)
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

# Discover xtensa-lx106-elf-gcc:
#   1. Explicit UC_TOOLCHAIN_DIR cache/env variable
#   2. Repo-local tools/.toolchains/xtensa-lx106-elf/bin
#   3. System PATH
set(_uc_xtensa_search_hints "")
if(DEFINED UC_TOOLCHAIN_DIR AND NOT "${UC_TOOLCHAIN_DIR}" STREQUAL "")
    list(APPEND _uc_xtensa_search_hints "${UC_TOOLCHAIN_DIR}" "${UC_TOOLCHAIN_DIR}/bin")
elseif(DEFINED ENV{UC_TOOLCHAIN_DIR} AND NOT "$ENV{UC_TOOLCHAIN_DIR}" STREQUAL "")
    list(APPEND _uc_xtensa_search_hints "$ENV{UC_TOOLCHAIN_DIR}" "$ENV{UC_TOOLCHAIN_DIR}/bin")
endif()
list(APPEND _uc_xtensa_search_hints
    "${CMAKE_CURRENT_LIST_DIR}/../../tools/.toolchains/xtensa-lx106-elf/bin"
)

find_program(CMAKE_C_COMPILER
    NAMES xtensa-lx106-elf-gcc
    HINTS ${_uc_xtensa_search_hints}
)

if(NOT CMAKE_C_COMPILER)
    message(FATAL_ERROR
        "xtensa-lx106-elf-gcc not found.\n"
        "Install the ESP8266 Xtensa GCC toolchain and either add it to PATH,\n"
        "place it in tools/.toolchains/xtensa-lx106-elf/bin, or pass:\n"
        "  -DUC_TOOLCHAIN_DIR=/path/to/xtensa-lx106-elf/bin"
    )
endif()

get_filename_component(_uc_tc_bin "${CMAKE_C_COMPILER}" DIRECTORY)

set(CMAKE_ASM_COMPILER "${CMAKE_C_COMPILER}")
find_program(CMAKE_CXX_COMPILER NAMES xtensa-lx106-elf-g++     HINTS "${_uc_tc_bin}")
find_program(CMAKE_AR           NAMES xtensa-lx106-elf-ar      HINTS "${_uc_tc_bin}")
find_program(CMAKE_RANLIB       NAMES xtensa-lx106-elf-ranlib  HINTS "${_uc_tc_bin}")
find_program(CMAKE_OBJCOPY      NAMES xtensa-lx106-elf-objcopy HINTS "${_uc_tc_bin}")
find_program(CMAKE_OBJDUMP      NAMES xtensa-lx106-elf-objdump HINTS "${_uc_tc_bin}")
find_program(CMAKE_SIZE         NAMES xtensa-lx106-elf-size    HINTS "${_uc_tc_bin}")

# Core Xtensa LX106 compilation flags
set(UC_ARCH_C_FLAGS
    "-mlongcalls -mtext-section-literals -ffunction-sections -fdata-sections -fno-common -ffreestanding"
)
set(UC_ARCH_ASM_FLAGS
    "-mlongcalls -mtext-section-literals"
)
set(UC_ARCH_LD_FLAGS
    "-nostdlib -Wl,--gc-sections -Wl,--no-check-sections"
)

set(CMAKE_C_FLAGS_INIT   "${UC_ARCH_C_FLAGS}")
set(CMAKE_ASM_FLAGS_INIT "${UC_ARCH_ASM_FLAGS}")
set(CMAKE_EXE_LINKER_FLAGS_INIT "${UC_ARCH_LD_FLAGS}")

set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE ONLY)
