/*
 * @file    crt0.S
 * @brief   ESP8266 bare-metal reset entry point (`call_user_start`).
 * @details Entered directly from the ESP8266 Mask ROM after it loads IRAM and
 *          DRAM segments from flash 0x00000.bin.
 *
 *          Startup Steps:
 *            1. Mask all maskable interrupts (`rsil 15`)
 *            2. Clear return register `a0` and load initial 16-byte aligned SP
 *            3. Zero `.bss` (`_bss_start` .. `_bss_end`) in 32-bit words
 *            4. Call `esp8266_soc_early_init()` in IRAM (WDT off, IROM cache on)
 *            5. Call `esp8266_boot_main()` in IROM via indirect `callx0`
 *               (required because IROM 0x4021xxxx is >1 MB from IRAM 0x4010xxxx)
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
    /* Step 1: Mask all maskable interrupts during early bring-up */
    rsil    a2, 15

    /* Step 2: Clear return address for clean backtraces & load initial SP */
    movi    a0, 0
    movi    a1, _stack_top

    /* Step 3: Zero-initialize .bss (both bounds are 4-byte aligned) */
    movi    a2, _bss_start
    movi    a3, _bss_end
    movi    a4, 0
    bgeu    a2, a3, .L_bss_done

.L_bss_loop:
    s32i    a4, a2, 0
    addi    a2, a2, 4
    bltu    a2, a3, .L_bss_loop

.L_bss_done:
    /* Step 4: Run IRAM-resident SoC early initialization */
    movi    a2, esp8266_soc_early_init
    callx0  a2

    /* Step 5: Jump into IROM-resident boot continuation */
    movi    a2, esp8266_boot_main
    callx0  a2

    /* Safety halt if esp8266_boot_main ever unexpectedly returns */
.L_halt:
    waiti   15
    j       .L_halt

    .size call_user_start, . - call_user_start
