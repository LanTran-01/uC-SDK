/*
 * Xtensa LX106 Relocatable Exception & Interrupt Vector Table
 *
 * Must be placed in IRAM (.iram.vectors) and aligned to 256 bytes (0x100)
 * as required by the Xtensa VECBASE special register.
 */

#include "xtensa_specreg.h"

    .section .iram.vectors, "ax"
    .balign 0x100

    .global _xt_vecbase
    .type   _xt_vecbase, @object
_xt_vecbase:

    /* +0x10: Level-2 / Debug Exception Vector */
    .org _xt_vecbase + XT_LX106_VECOFS_DEBUG
    .global _xt_vec_debug
_xt_vec_debug:
    wsr     a0, XT_SR_EXCSAVE_2
    j       _xt_debug_exc

    /* +0x20: Level-3 / NMI Vector */
    .org _xt_vecbase + XT_LX106_VECOFS_NMI
    .global _xt_vec_nmi
_xt_vec_nmi:
    wsr     a0, XT_SR_EXCSAVE_3
    j       _xt_nmi_exc

    /* +0x30: Kernel Exception Vector (PS.UM == 0) */
    .org _xt_vecbase + XT_LX106_VECOFS_KERNEL
    .global _xt_vec_kernel
_xt_vec_kernel:
    wsr     a0, XT_SR_EXCSAVE_1
    j       _xt_kernel_exc

    /* +0x50: User Exception & Level-1 Interrupt Vector (PS.UM == 1) */
    .org _xt_vecbase + XT_LX106_VECOFS_USER
    .global _xt_vec_user
_xt_vec_user:
    wsr     a0, XT_SR_EXCSAVE_1
    j       _xt_user_exc

    /* +0x70: Double Exception Vector (exception while PS.EXCM == 1) */
    .org _xt_vecbase + XT_LX106_VECOFS_DOUBLEEXC
    .global _xt_vec_double
_xt_vec_double:
    wsr     a0, XT_SR_EXCSAVE_1
    j       _xt_double_exc

    .size _xt_vecbase, . - _xt_vecbase
