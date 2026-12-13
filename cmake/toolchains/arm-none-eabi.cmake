# =============================================================================
# @file    arm-none-eabi.cmake
# @brief   CMake cross-compilation toolchain file for future ARM Cortex-M ports.
# @details Discovers `arm-none-eabi-gcc` and companion binutils from optional
#          UC_TOOLCHAIN_DIR, standard macOS ArmGNUToolchain paths, or PATH.
#
# @param   UC_TOOLCHAIN_DIR  (Optional) Custom path to arm-none-eabi bin folder.
# =============================================================================

set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR arm)
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

set(_uc_arm_search_hints "")
if(DEFINED UC_TOOLCHAIN_DIR AND NOT "${UC_TOOLCHAIN_DIR}" STREQUAL "")
    list(APPEND _uc_arm_search_hints "${UC_TOOLCHAIN_DIR}" "${UC_TOOLCHAIN_DIR}/bin")
endif()
list(APPEND _uc_arm_search_hints
    "/Applications/ArmGNUToolchain/15.3.rel1/arm-none-eabi/bin"
    "${CMAKE_CURRENT_LIST_DIR}/../../tools/.toolchains/arm-none-eabi/bin"
)

find_program(CMAKE_C_COMPILER
    NAMES arm-none-eabi-gcc
    HINTS ${_uc_arm_search_hints}
)

if(NOT CMAKE_C_COMPILER)
    message(FATAL_ERROR
        "arm-none-eabi-gcc not found. Install Arm GNU Toolchain or pass -DUC_TOOLCHAIN_DIR=<bin>."
    )
endif()

get_filename_component(_uc_tc_bin "${CMAKE_C_COMPILER}" DIRECTORY)

set(CMAKE_ASM_COMPILER "${CMAKE_C_COMPILER}")
find_program(CMAKE_CXX_COMPILER NAMES arm-none-eabi-g++     HINTS "${_uc_tc_bin}")
find_program(CMAKE_AR           NAMES arm-none-eabi-ar      HINTS "${_uc_tc_bin}")
find_program(CMAKE_RANLIB       NAMES arm-none-eabi-ranlib  HINTS "${_uc_tc_bin}")
find_program(CMAKE_OBJCOPY      NAMES arm-none-eabi-objcopy HINTS "${_uc_tc_bin}")
find_program(CMAKE_OBJDUMP      NAMES arm-none-eabi-objdump HINTS "${_uc_tc_bin}")
find_program(CMAKE_SIZE         NAMES arm-none-eabi-size    HINTS "${_uc_tc_bin}")

set(CMAKE_C_FLAGS_INIT          "-ffunction-sections -fdata-sections -fno-common -ffreestanding")
set(CMAKE_EXE_LINKER_FLAGS_INIT "-nostdlib -Wl,--gc-sections")

set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE ONLY)
