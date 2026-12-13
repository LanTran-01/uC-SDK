/*
 * @file    vectors.S
 * @brief   Xtensa LX106 relocatable exception and interrupt vector table.
 * @details Placed at the start of IRAM (.iram.vectors, 256-byte aligned for
 *          VECBASE). Each vector slot is small (16-32 bytes), so it saves a0
 *          into the matching EXCSAVE_n register and jumps into `context.S`.
 */

#include "xtensa_specreg.h"

    .section .iram.vectors, "ax"
    .balign 0x100

    .global xt_vecbase
    .type   xt_vecbase, @object
xt_vecbase:

    /* +0x10: Level-2 / Debug Exception Vector */
    .org xt_vecbase + XT_LX106_VECOFS_DEBUG
    .global xt_vec_debug
xt_vec_debug:
    wsr     a0, XT_SR_EXCSAVE_2
    j       xt_debug_exc

    /* +0x20: Level-3 / NMI Vector */
    .org xt_vecbase + XT_LX106_VECOFS_NMI
    .global xt_vec_nmi
xt_vec_nmi:
    wsr     a0, XT_SR_EXCSAVE_3
    j       xt_nmi_exc

    /* +0x30: Kernel Exception Vector (PS.UM == 0) */
    .org xt_vecbase + XT_LX106_VECOFS_KERNEL
    .global xt_vec_kernel
xt_vec_kernel:
    wsr     a0, XT_SR_EXCSAVE_1
    j       xt_kernel_exc

    /* +0x50: User Exception & Level-1 Interrupt Vector (PS.UM == 1) */
    .org xt_vecbase + XT_LX106_VECOFS_USER
    .global xt_vec_user
xt_vec_user:
    wsr     a0, XT_SR_EXCSAVE_1
    j       xt_user_exc

    /* +0x70: Double Exception Vector (fault while PS.EXCM == 1) */
    .org xt_vecbase + XT_LX106_VECOFS_DOUBLEEXC
    .global xt_vec_double
xt_vec_double:
    wsr     a0, XT_SR_EXCSAVE_1
    j       xt_double_exc

    .size xt_vecbase, . - xt_vecbase
