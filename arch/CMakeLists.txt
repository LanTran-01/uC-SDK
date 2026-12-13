# =============================================================================
# @file    arch/CMakeLists.txt
# @brief   Dispatches build configuration to the active CPU architecture tree.
# @details Reads `UC_ARCH` (populated by `boards/<UC_BOARD>/board.cmake`) and
#          loads the matching ISA subdirectory (`xtensa/`, future `arm/`).
#
# @param   UC_ARCH  Active ISA name: xtensa | arm | host.
# =============================================================================

if(UC_ARCH STREQUAL "xtensa")
    add_subdirectory(xtensa)
elseif(UC_ARCH STREQUAL "host")
    # Minimal placeholder targets for native host build-system verification
    add_library(uc_soc_headers INTERFACE)
    add_library(uc_arch INTERFACE)
    target_link_libraries(uc_arch INTERFACE uc_headers)
    add_library(uc_arch_startup INTERFACE)
else()
    message(FATAL_ERROR "Architecture '${UC_ARCH}' is not yet implemented in arch/CMakeLists.txt.")
endif()
