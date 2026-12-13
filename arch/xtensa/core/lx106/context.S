/*
 * Xtensa LX106 Call0 ABI Exception Entry, IRQ Dispatch Bridge, and
 * RTOS Context Switch Assembly.
 *
 * Entirely IRAM-resident (.iram.text) so interrupts and task switches
 * remain safe even when SPI flash cache is disabled.
 */

#include "xtensa_frame.h"
#include "xtensa_specreg.h"

    .section .iram.text, "ax"
    .literal_position

    .extern xtensa_lx106_irq_dispatch
    .extern xtensa_lx106_exc_dispatch

/*
 * Common Level-1 Exception & Interrupt Entry (User & Kernel Vectors).
 *
 * Entry state:
 *   - Hardware saved PC -> EPC_1, set PS.EXCM = 1, set EXCCAUSE / EXCVADDR
 *   - Vector stub saved original a0 -> EXCSAVE_1
 */
    .balign 4
    .global _xt_kernel_exc
    .type   _xt_kernel_exc, @function
_xt_kernel_exc:
    /* Fall through to unified Call0 handler */

    .global _xt_user_exc
    .type   _xt_user_exc, @function
_xt_user_exc:
    /* Allocate 16-byte-aligned Call0 exception frame on current stack */
    addi    a1, a1, -XT_STK_FRMSZ

    /* Save general-purpose registers a2..a15 first */
    s32i    a2,  a1, XT_STK_A2
    s32i    a3,  a1, XT_STK_A3
    s32i    a4,  a1, XT_STK_A4
    s32i    a5,  a1, XT_STK_A5
    s32i    a6,  a1, XT_STK_A6
    s32i    a7,  a1, XT_STK_A7
    s32i    a8,  a1, XT_STK_A8
    s32i    a9,  a1, XT_STK_A9
    s32i    a10, a1, XT_STK_A10
    s32i    a11, a1, XT_STK_A11
    s32i    a12, a1, XT_STK_A12
    s32i    a13, a1, XT_STK_A13
    s32i    a14, a1, XT_STK_A14
    s32i    a15, a1, XT_STK_A15

    /* Save original a0 (from EXCSAVE_1) and pre-exception SP (a1) */
    rsr     a2, XT_SR_EXCSAVE_1
    s32i    a2, a1, XT_STK_A0
    addi    a2, a1, XT_STK_FRMSZ
    s32i    a2, a1, XT_STK_A1

    /* Save CPU exception & shift state */
    rsr     a2, XT_SR_EPC_1
    s32i    a2, a1, XT_STK_PC
    rsr     a2, XT_SR_PS
    s32i    a2, a1, XT_STK_PS
    rsr     a2, XT_SR_SAR
    s32i    a2, a1, XT_STK_SAR
    rsr     a3, XT_SR_EXCCAUSE
    s32i    a3, a1, XT_STK_EXCCAUSE
    rsr     a2, XT_SR_EXCVADDR
    s32i    a2, a1, XT_STK_EXCVADDR

    /*
     * Clear PS.EXCM while keeping Level-1 interrupts masked (INTLEVEL = 1)
     * so C handlers run normally without risking a Double Exception.
     */
    movi    a2, (XT_PS_UM | XT_PS_INTLEVEL(XT_LX106_EXCM_LEVEL))
    wsr     a2, XT_SR_PS
    rsync

    /* Pass pointer to saved struct xtensa_call0_frame in a2 */
    mov     a2, a1
    movi    a4, XT_EXCCAUSE_LEVEL1_INTERRUPT
    beq     a3, a4, .L_dispatch_irq

    call0   xtensa_lx106_exc_dispatch
    mov     a1, a2
    j       _xt_restore_context

.L_dispatch_irq:
    call0   xtensa_lx106_irq_dispatch
    /* C dispatcher returns either the same frame SP or a new task's SP */
    mov     a1, a2

/*
 * Restore Call0 frame pointed to by a1 and return via RFE.
 * Shared by exception return, RTOS context switch, and first-task launch.
 */
    .balign 4
    .global _xt_restore_context
    .type   _xt_restore_context, @function
_xt_restore_context:
    /*
     * Restore PS with EXCM forced to 1 so Level-1 interrupts remain masked
     * while EPC_1, SAR, and general registers are restored. RFE atomically
     * clears PS.EXCM and jumps to EPC_1.
     */
    l32i    a2, a1, XT_STK_PS
    movi    a3, XT_PS_EXCM
    or      a2, a2, a3
    wsr     a2, XT_SR_PS
    rsync

    l32i    a2, a1, XT_STK_PC
    wsr     a2, XT_SR_EPC_1
    l32i    a2, a1, XT_STK_SAR
    wsr     a2, XT_SR_SAR
    rsync

    /* Restore general-purpose registers */
    l32i    a0,  a1, XT_STK_A0
    l32i    a2,  a1, XT_STK_A2
    l32i    a3,  a1, XT_STK_A3
    l32i    a4,  a1, XT_STK_A4
    l32i    a5,  a1, XT_STK_A5
    l32i    a6,  a1, XT_STK_A6
    l32i    a7,  a1, XT_STK_A7
    l32i    a8,  a1, XT_STK_A8
    l32i    a9,  a1, XT_STK_A9
    l32i    a10, a1, XT_STK_A10
    l32i    a11, a1, XT_STK_A11
    l32i    a12, a1, XT_STK_A12
    l32i    a13, a1, XT_STK_A13
    l32i    a14, a1, XT_STK_A14
    l32i    a15, a1, XT_STK_A15

    /* Pop exception frame and return from exception */
    addi    a1, a1, XT_STK_FRMSZ
    rfe

    .size _xt_user_exc, . - _xt_user_exc

/*
 * void uc_arch_start_first_task(void *first_sp)
 *
 * Call0 ABI passes `first_sp` in a2. Switch stack pointer and restore its
 * synthetic initial frame to launch the first RTOS task.
 */
    .balign 4
    .global uc_arch_start_first_task
    .type   uc_arch_start_first_task, @function
uc_arch_start_first_task:
    mov     a1, a2
    j       _xt_restore_context
    .size uc_arch_start_first_task, . - uc_arch_start_first_task

/*
 * Weak default handlers for Debug (L2), NMI (L3), and Double Exception.
 * Can be overridden by SoC/debugger implementations as needed.
 */
    .balign 4
    .weak   _xt_debug_exc
    .type   _xt_debug_exc, @function
_xt_debug_exc:
    rsr     a0, XT_SR_EXCSAVE_2
    rfi     2
    .size _xt_debug_exc, . - _xt_debug_exc

    .balign 4
    .weak   _xt_nmi_exc
    .type   _xt_nmi_exc, @function
_xt_nmi_exc:
    rsr     a0, XT_SR_EXCSAVE_3
    rfi     3
    .size _xt_nmi_exc, . - _xt_nmi_exc

    .balign 4
    .weak   _xt_double_exc
    .type   _xt_double_exc, @function
_xt_double_exc:
1:
    j       1b
    .size _xt_double_exc, . - _xt_double_exc
