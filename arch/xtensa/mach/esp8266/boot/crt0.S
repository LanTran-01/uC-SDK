/*
 * ESP8266 Reset / Boot Entry (Direct ROM Boot)
 *
 * The ESP8266 Mask ROM loads IRAM and DRAM segments from flash 0x00000.bin
 * and jumps directly to `call_user_start` in IRAM. At entry, SPI flash
 * instruction cache (0x40210000) is NOT yet enabled and .bss is uninitialized.
 */

    .section .entry.text, "ax"
    .literal_position

    .extern _stack_top
    .extern _bss_start
    .extern _bss_end
    .extern esp8266_soc_early_init
    .extern esp8266_boot_main

    .balign 4
    .global call_user_start
    .type   call_user_start, @function
call_user_start:
    /* Mask all maskable interrupts during early bring-up */
    rsil    a2, 15

    /* Clear return address for clean debugger backtraces & set initial SP */
    movi    a0, 0
    movi    a1, _stack_top

    /* Zero-initialize .bss (both bounds are 4-byte aligned in linker script) */
    movi    a2, _bss_start
    movi    a3, _bss_end
    movi    a4, 0
    bgeu    a2, a3, .L_bss_done

.L_bss_loop:
    s32i    a4, a2, 0
    addi    a2, a2, 4
    bltu    a2, a3, .L_bss_loop

.L_bss_done:
    /*
     * Run IRAM-resident SoC early init (disables WDT, enables SPI flash
     * instruction cache at 0x40210000, installs IRAM VECBASE).
     */
    movi    a2, esp8266_soc_early_init
    callx0  a2

    /*
     * Jump into IROM-resident boot continuation using indirect callx0
     * because IROM (0x4021xxxx) is > 1 MB from IRAM (0x4010xxxx), outside
     * direct call0 range.
     */
    movi    a2, esp8266_boot_main
    callx0  a2

    /* Safety halt if esp8266_boot_main ever returns */
.L_halt:
    waiti   15
    j       .L_halt

    .size call_user_start, . - call_user_start
