# =============================================================================
# @file    rtos/CMakeLists.txt
# @brief   Selects and builds the active RTOS/OSAL backend (`uc_rtos`).
# @details Controlled by `UC_RTOS`:
#            - `none`     : Bare-metal no-scheduler backend (current default)
#            - `uc_rtos`  : Planned custom minimal preemptive RTOS
#            - `freertos` : Planned optional FreeRTOS OSAL adapter
#
# @param   UC_RTOS  Selected RTOS backend name.
# =============================================================================

if(UC_RTOS STREQUAL "none")
    add_library(uc_rtos INTERFACE)
    target_link_libraries(uc_rtos INTERFACE uc_headers)
else()
    message(FATAL_ERROR
        "RTOS backend '${UC_RTOS}' is not yet implemented (currently available: none)."
    )
endif()
