# =============================================================================
# @file    uc_firmware.cmake
# @brief   Reusable CMake helper for defining firmware executable targets.
# @details Provides `uc_add_firmware()` which compiles an application into
#          `build/<preset>/firmware/<app>.elf`, links `uc_sdk` and startup
#          objects (`uc_arch_startup`), emits a `.map` file, prints section
#          sizes, and wires ESP8266 `.bin` image packing + `flash` targets.
# =============================================================================

# -----------------------------------------------------------------------------
# @brief   Register a firmware application executable and post-build targets.
# @param   app_name  Logical firmware name (produces <app_name>.elf & .bin).
# @param   SOURCES   List of C/ASM application source files.
# @param   INCLUDES  (Optional) Extra private include directories for the app.
# @param   LIBS      (Optional) Extra CMake libraries to link into the app.
# -----------------------------------------------------------------------------
function(uc_add_firmware app_name)
    cmake_parse_arguments(ARG "" "" "SOURCES;INCLUDES;LIBS" ${ARGN})

    set(_elf_target "${app_name}.elf")
    set(_fw_dir "${CMAKE_BINARY_DIR}/firmware")
    file(MAKE_DIRECTORY "${_fw_dir}")

    # Link uc_arch_startup OBJECTs directly so --gc-sections never drops crt0/vectors
    add_executable(${_elf_target}
        ${ARG_SOURCES}
        $<TARGET_OBJECTS:uc_arch_startup>
    )

    set_target_properties(${_elf_target} PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${_fw_dir}"
        C_STANDARD 11
        C_STANDARD_REQUIRED ON
        C_EXTENSIONS OFF
    )

    if(ARG_INCLUDES)
        target_include_directories(${_elf_target} PRIVATE ${ARG_INCLUDES})
    endif()

    target_compile_options(${_elf_target} PRIVATE -Wall -Wextra -Werror)

    target_link_libraries(${_elf_target}
        PRIVATE
            uc_sdk
            ${ARG_LIBS}
    )

    # Generate linker memory map for IRAM/DRAM/IROM footprint audits
    target_link_options(${_elf_target} PRIVATE
        "-Wl,-Map=${_fw_dir}/${app_name}.map"
    )

    # Link libgcc last on freestanding cross-targets for soft division/shift helpers
    if(NOT UC_ARCH STREQUAL "host")
        target_link_libraries(${_elf_target} PRIVATE gcc)
    endif()

    # Post-build section size summary + explicit `size` Ninja target
    if(CMAKE_SIZE)
        add_custom_command(TARGET ${_elf_target} POST_BUILD
            COMMAND ${CMAKE_SIZE} -A "${_fw_dir}/${app_name}.elf"
            COMMENT "Firmware memory footprint (${app_name}.elf)"
        )
        add_custom_target(size
            COMMAND ${CMAKE_SIZE} -A "${_fw_dir}/${app_name}.elf"
            DEPENDS ${_elf_target}
            COMMENT "Printing section sizes for ${app_name}.elf"
        )
    endif()

    # Optional disassembly listing target (`cmake --build ... --target disasm`)
    if(CMAKE_OBJDUMP)
        add_custom_target(disasm
            COMMAND ${CMAKE_OBJDUMP} -d -S "${_fw_dir}/${app_name}.elf" > "${_fw_dir}/${app_name}.lst"
            DEPENDS ${_elf_target}
            COMMENT "Generating disassembly ${_fw_dir}/${app_name}.lst"
        )
    endif()

    # ESP8266 v1 direct ROM boot packaging (0x00000.bin + 0x10000.bin) & flashing
    if(UC_SOC STREQUAL "esp8266")
        find_program(_esptool_exe NAMES esptool.py esptool)
        if(_esptool_exe)
            add_custom_command(TARGET ${_elf_target} POST_BUILD
                COMMAND ${_esptool_exe} --chip esp8266 elf2image
                    --version=1
                    --flash_mode ${UC_FLASH_MODE}
                    --flash_size ${UC_FLASH_SIZE_MB}MB
                    -o "${_fw_dir}/${app_name}-"
                    "${_fw_dir}/${app_name}.elf"
                COMMENT "Packing ESP8266 ROM boot images (${app_name}-0x00000.bin & 0x10000.bin)"
            )

            set(UC_FLASH_PORT "/dev/cu.usbserial-0001" CACHE STRING "Serial port for flashing")
            set(UC_FLASH_BAUD "460800" CACHE STRING "Baud rate for flashing")

            add_custom_target(flash
                COMMAND ${_esptool_exe} --chip esp8266
                    --port "${UC_FLASH_PORT}"
                    --baud "${UC_FLASH_BAUD}"
                    write_flash
                    --flash_mode ${UC_FLASH_MODE}
                    --flash_size ${UC_FLASH_SIZE_MB}MB
                    0x00000 "${_fw_dir}/${app_name}-0x00000.bin"
                    0x10000 "${_fw_dir}/${app_name}-0x10000.bin"
                DEPENDS ${_elf_target}
                COMMENT "Flashing ${app_name} to ESP8266 on ${UC_FLASH_PORT}"
            )
        else()
            message(STATUS "esptool not found in PATH — ELF will build, skipping automatic .bin/flash targets.")
        endif()
    endif()
endfunction()
