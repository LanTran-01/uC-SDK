/*
 * @file    context.S
 * @brief   Xtensa LX106 Call0 ABI exception entry, IRQ bridge, and context switch.
 * @details Resides entirely in IRAM (.iram.text) so interrupts and RTOS task
 *          switches execute safely even when SPI flash cache is disabled.
 *
 *          Flow on Level-1 IRQ or Exception:
 *            1. Save full Call0 frame (a0..a15, PC, PS, SAR, EXCCAUSE, EXCVADDR)
 *            2. Clear PS.EXCM while masking Level-1 IRQs (INTLEVEL = 1)
 *            3. Call C dispatcher (`xtensa_lx106_irq_dispatch` or `exc_dispatch`)
 *            4. Switch stack pointer `a1` to returned SP (same or next RTOS task)
 *            5. Restore registers with PS.EXCM = 1 and return atomically via `rfe`
 */

#include "xtensa_frame.h"
#include "xtensa_specreg.h"

    .section .iram.text, "ax"
    .literal_position

    .extern xtensa_lx106_irq_dispatch
    .extern xtensa_lx106_exc_dispatch

/*
 * @brief   Unified Level-1 exception & interrupt handler (User & Kernel vectors).
 */
    .balign 4
    .global xt_kernel_exc
    .type   xt_kernel_exc, @function
xt_kernel_exc:
    /* Fall through to unified Call0 handler */

    .global xt_user_exc
    .type   xt_user_exc, @function
xt_user_exc:
    /* Step 1: Reserve 96-byte (16-byte aligned) Call0 exception frame */
    addi    a1, a1, -XT_STK_FRMSZ

    /* Save general-purpose registers a2..a15 */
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

    /* Save original a0 (stashed in EXCSAVE_1 by vector stub) & original SP */
    rsr     a2, XT_SR_EXCSAVE_1
    s32i    a2, a1, XT_STK_A0
    addi    a2, a1, XT_STK_FRMSZ
    s32i    a2, a1, XT_STK_A1

    /* Save CPU program counter, status, shift register, and fault cause */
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
     * Step 2: Clear PS.EXCM while keeping Level-1 interrupts masked (level 1)
     * so C handlers execute normally without double-exception hazards.
     */
    movi    a2, (XT_PS_UM | XT_PS_INTLEVEL(XT_LX106_EXCM_LEVEL))
    wsr     a2, XT_SR_PS
    rsync

    /* Step 3: Dispatch to C IRQ handler or synchronous exception handler */
    mov     a2, a1
    movi    a4, XT_EXCCAUSE_LEVEL1_INTERRUPT
    beq     a3, a4, .L_dispatch_irq

    call0   xtensa_lx106_exc_dispatch
    mov     a1, a2
    j       xt_restore_context

.L_dispatch_irq:
    call0   xtensa_lx106_irq_dispatch
    /* Step 4: Adopt returned stack pointer (enables zero-overhead task switch) */
    mov     a1, a2

/*
 * @brief   Restore Call0 context frame at `a1` and return atomically via RFE.
 * @details Shared by IRQ return, RTOS context switches, and first-task start.
 */
    .balign 4
    .global xt_restore_context
    .type   xt_restore_context, @function
xt_restore_context:
    /*
     * Step 5: Restore PS with EXCM forced to 1 so Level-1 interrupts stay
     * masked while EPC_1, SAR, and a0..a15 are reloaded. RFE atomically clears
     * EXCM and jumps to EPC_1.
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

    /* Reload general-purpose registers */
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

    .size xt_user_exc, . - xt_user_exc

/*
 * @brief   Launch the first RTOS task from its prepared Call0 stack frame.
 * @param   a2  Initial stack pointer returned by uc_arch_stack_init().
 */
    .balign 4
    .global uc_arch_start_first_task
    .type   uc_arch_start_first_task, @function
uc_arch_start_first_task:
    mov     a1, a2
    j       xt_restore_context
    .size uc_arch_start_first_task, . - uc_arch_start_first_task

/*
 * @brief   Weak default handlers for Debug (L2), NMI (L3), and Double Exception.
 */
    .balign 4
    .weak   xt_debug_exc
    .type   xt_debug_exc, @function
xt_debug_exc:
    rsr     a0, XT_SR_EXCSAVE_2
    rfi     2
    .size xt_debug_exc, . - xt_debug_exc

    .balign 4
    .weak   xt_nmi_exc
    .type   xt_nmi_exc, @function
xt_nmi_exc:
    rsr     a0, XT_SR_EXCSAVE_3
    rfi     3
    .size xt_nmi_exc, . - xt_nmi_exc

    .balign 4
    .weak   xt_double_exc
    .type   xt_double_exc, @function
xt_double_exc:
1:
    j       1b
    .size xt_double_exc, . - xt_double_exc
