# =============================================================================
# @file    arch/xtensa/CMakeLists.txt
# @brief   Builds Xtensa CPU core (`core/lx106`) and SoC support (`mach/esp8266`).
# @details Defines three CMake targets enforcing strict include boundaries:
#            - `uc_soc_headers`  (INTERFACE): Private ESP8266 MMIO/ROM headers
#            - `uc_arch_startup` (OBJECT)   : `vectors.S` + `crt0.S` (always linked)
#            - `uc_arch`         (STATIC)   : Core IRQ/CPU/context + SoC init + .ld scripts
#
# @param   UC_CPU   Active Xtensa core (currently: lx106).
# @param   UC_SOC   Active Xtensa SoC (currently: esp8266).
# =============================================================================

if(NOT UC_CPU STREQUAL "lx106")
    message(FATAL_ERROR "Xtensa CPU '${UC_CPU}' is not yet implemented (currently supported: lx106).")
endif()

if(NOT UC_SOC STREQUAL "esp8266")
    message(FATAL_ERROR "Xtensa SoC '${UC_SOC}' is not yet implemented (currently supported: esp8266).")
endif()

set(_xtensa_inc  "${CMAKE_CURRENT_SOURCE_DIR}/include")
set(_lx106_dir   "${CMAKE_CURRENT_SOURCE_DIR}/core/lx106")
set(_esp8266_dir "${CMAKE_CURRENT_SOURCE_DIR}/mach/esp8266")

# Private SoC MMIO & Mask ROM headers (linked PRIVATE by arch/ and SoC drivers)
add_library(uc_soc_headers INTERFACE)
target_include_directories(uc_soc_headers
    INTERFACE
        "${_esp8266_dir}/include"
)

# Startup & vector table as OBJECT library so --gc-sections never drops entry/vectors
add_library(uc_arch_startup OBJECT
    "${_lx106_dir}/vectors.S"
    "${_esp8266_dir}/boot/crt0.S"
)
target_include_directories(uc_arch_startup
    PRIVATE
        "${_xtensa_inc}"
        "${_esp8266_dir}/include"
)
target_link_libraries(uc_arch_startup PRIVATE uc_headers)

# Core LX106 & ESP8266 SoC static runtime library
add_library(uc_arch STATIC
    "${_lx106_dir}/context.S"
    "${_lx106_dir}/cpu.c"
    "${_lx106_dir}/irq.c"
    "${_esp8266_dir}/boot/soc_init.c"
)

set_target_properties(uc_arch PROPERTIES
    C_STANDARD 11
    C_STANDARD_REQUIRED ON
    C_EXTENSIONS OFF
)

# Keep Xtensa-internal headers strictly PRIVATE inside arch/xtensa/
target_include_directories(uc_arch
    PRIVATE
        "${_xtensa_inc}"
)

target_compile_options(uc_arch PRIVATE
    $<$<COMPILE_LANGUAGE:C>:-Wall -Wextra -Werror>
)

target_link_libraries(uc_arch
    PUBLIC
        uc_headers
    PRIVATE
        uc_soc_headers
)

# Propagate ESP8266 ROM & 4 MB direct-boot linker scripts to final ELF link
target_link_options(uc_arch
    INTERFACE
        "-T${_esp8266_dir}/ld/esp8266.rom.ld"
        "-T${_esp8266_dir}/ld/esp8266.flash.4m.ld"
)
