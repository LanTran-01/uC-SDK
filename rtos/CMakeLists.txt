# RTOS / OSAL Backend Selection

if(UC_RTOS STREQUAL "none")
    add_library(uc_rtos INTERFACE)
    target_link_libraries(uc_rtos INTERFACE uc_headers)
else()
    message(FATAL_ERROR
        "RTOS backend '${UC_RTOS}' is not yet implemented (currently available: none)."
    )
endif()
