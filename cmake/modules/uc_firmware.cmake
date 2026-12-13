# uC-SDK Firmware Target Helper (ELF, MAP, Disassembly, Size, ESP8266 .bin)

function(uc_add_firmware app_name)
    cmake_parse_arguments(ARG "" "" "SOURCES;INCLUDES;LIBS" ${ARGN})

    set(_elf_target "${app_name}.elf")
    set(_fw_dir "${CMAKE_BINARY_DIR}/firmware")
    file(MAKE_DIRECTORY "${_fw_dir}")

    add_executable(${_elf_target}
        ${ARG_SOURCES}
        $<TARGET_OBJECTS:uc_arch_startup>
    )

    set_target_properties(${_elf_target} PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${_fw_dir}"
        C_STANDARD 11
        C_STANDARD_REQUIRED ON
        C_EXTENSIONS ON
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

    # Emit linker memory map for IRAM/DRAM/IROM inspection
    target_link_options(${_elf_target} PRIVATE
        "-Wl,-Map=${_fw_dir}/${app_name}.map"
    )

    # Link libgcc last for freestanding division/shift helpers when cross-compiling
    if(NOT UC_ARCH STREQUAL "host")
        target_link_libraries(${_elf_target} PRIVATE gcc)
    endif()

    # Post-build size summary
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

    # Disassembly listing (.lst)
    if(CMAKE_OBJDUMP)
        add_custom_target(disasm
            COMMAND ${CMAKE_OBJDUMP} -d -S "${_fw_dir}/${app_name}.elf" > "${_fw_dir}/${app_name}.lst"
            DEPENDS ${_elf_target}
            COMMENT "Generating disassembly ${_fw_dir}/${app_name}.lst"
        )
    endif()

    # ESP8266 direct ROM boot .bin image packing (0x00000.bin & 0x10000.bin)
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
