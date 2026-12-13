/**
 * @file    xtensa_specreg.h
 * @brief   Xtensa ISA special register numbers, PS flags, and LX106 constants.
 * @details Shared between C sources and preprocessed assembly (.S) files.
 *          Numeric constants used inside assembly omit C `U` suffixes so GNU
 *          `as` parses them cleanly; C-only masks include explicit `U` suffixes.
 */

#ifndef UC_ARCH_XTENSA_SPECREG_H
#define UC_ARCH_XTENSA_SPECREG_H

/* --------------------------------------------------------------------------
 * Xtensa ISA Special Register Numbers (verified for Diamond 106Micro / LX106)
 * -------------------------------------------------------------------------- */
#define XT_SR_SAR        3   /**< Shift Amount Register. */
#define XT_SR_LITBASE    5   /**< Literal Base Register. */
#define XT_SR_EPC_1      177 /**< Exception Program Counter (Level 1). */
#define XT_SR_EPC_2      178 /**< Exception Program Counter (Level 2 / Debug). */
#define XT_SR_EPC_3      179 /**< Exception Program Counter (Level 3 / NMI). */
#define XT_SR_EPS_2      194 /**< Exception Processor State (Level 2). */
#define XT_SR_EPS_3      195 /**< Exception Processor State (Level 3). */
#define XT_SR_EXCSAVE_1  209 /**< Scratch save register for Level-1 vector stub. */
#define XT_SR_EXCSAVE_2  210 /**< Scratch save register for Level-2 vector stub. */
#define XT_SR_EXCSAVE_3  211 /**< Scratch save register for Level-3/NMI stub. */
#define XT_SR_INTERRUPT  226 /**< Pending interrupt bitmask (Read). */
#define XT_SR_INTSET     226 /**< Trigger software interrupts (Write). */
#define XT_SR_INTCLEAR   227 /**< Clear edge/software interrupts (Write). */
#define XT_SR_INTENABLE  228 /**< Enabled interrupt bitmask. */
#define XT_SR_PS         230 /**< Processor State register. */
#define XT_SR_VECBASE    231 /**< Relocatable vector table base (256-byte aligned). */
#define XT_SR_EXCCAUSE   232 /**< General exception cause code. */
#define XT_SR_DEBUGCAUSE 233 /**< Debug exception cause code. */
#define XT_SR_CCOUNT     234 /**< Free-running 32-bit CPU cycle counter. */
#define XT_SR_PRID       235 /**< Processor ID register. */
#define XT_SR_ICOUNT     236 /**< Instruction counter. */
#define XT_SR_EXCVADDR   238 /**< Faulting virtual/memory address. */
#define XT_SR_CCOMPARE_0 240 /**< Cycle counter comparator 0. */

/* --------------------------------------------------------------------------
 * Processor State (PS) Register Bitfields (LX106 Call0 ABI)
 * -------------------------------------------------------------------------- */
#define XT_PS_INTLEVEL_MASK  0x0000000F
#define XT_PS_INTLEVEL_SHIFT 0
#define XT_PS_INTLEVEL(lvl)  (((lvl) & 0x0F) << XT_PS_INTLEVEL_SHIFT)
#define XT_PS_EXCM           0x00000010 /**< Exception mode (masks <= EXCM_LEVEL). */
#define XT_PS_UM             0x00000020 /**< User Vector Mode (1 = UserExceptionVector). */

/* --------------------------------------------------------------------------
 * LX106 Exception & Interrupt Vector Offsets relative to VECBASE
 * -------------------------------------------------------------------------- */
#define XT_LX106_VECOFS_DEBUG      0x00000010 /**< Level-2 / Debug Exception. */
#define XT_LX106_VECOFS_NMI        0x00000020 /**< Level-3 / NMI Exception. */
#define XT_LX106_VECOFS_KERNEL     0x00000030 /**< Kernel Exception (PS.UM == 0). */
#define XT_LX106_VECOFS_USER       0x00000050 /**< User Exception & L1 IRQ (PS.UM == 1). */
#define XT_LX106_VECOFS_DOUBLEEXC  0x00000070 /**< Double Exception (fault while EXCM == 1). */

/* --------------------------------------------------------------------------
 * LX106 Interrupt Architecture Constants
 * -------------------------------------------------------------------------- */
#define XT_LX106_NUM_INTERRUPTS    15U /**< Total interrupt lines (0..14). */
#define XT_LX106_EXCM_LEVEL        1   /**< Max interrupt level masked by PS.EXCM. */
#define XT_LX106_IRQ_CCOMPARE0     6U  /**< Internal timer (CCOMPARE0 == CCOUNT). */
#define XT_LX106_IRQ_SOFT          7U  /**< Software interrupt (used for RTOS yield). */
#define XT_LX106_IRQ_NMI           14U /**< Non-maskable interrupt (Level 3). */

/**
 * @brief Mask of LX106 edge/software IRQ lines cleared via XT_SR_INTCLEAR.
 * @note  Bit 6 (CCOMPARE0) is cleared by writing CCOMPARE0; bits 7, 8, 10
 *        are cleared via INTCLEAR.
 */
#define XT_LX106_IRQ_CLEARABLE_MASK ((1UL << 7U) | (1UL << 8U) | (1UL << 10U))

/* --------------------------------------------------------------------------
 * General Exception Cause Codes (EXCCAUSE)
 * -------------------------------------------------------------------------- */
#define XT_EXCCAUSE_ILLEGAL             0  /**< Illegal instruction. */
#define XT_EXCCAUSE_SYSCALL             1  /**< SYSCALL instruction. */
#define XT_EXCCAUSE_INSTR_FETCH_ERROR   2  /**< Instruction fetch error. */
#define XT_EXCCAUSE_LOAD_STORE_ERROR    3  /**< Load/store error (e.g. unaligned IRAM/IROM). */
#define XT_EXCCAUSE_LEVEL1_INTERRUPT    4  /**< Level-1 interrupt. */
#define XT_EXCCAUSE_ALLOCA              5  /**< Stack extension assist (unused on Call0). */
#define XT_EXCCAUSE_INTEGER_DIV_ZERO    6  /**< Integer divide by zero. */
#define XT_EXCCAUSE_PRIVILEGED          8  /**< Privileged instruction. */
#define XT_EXCCAUSE_LOAD_STORE_ALIGN    9  /**< Load/store alignment fault. */
#define XT_EXCCAUSE_INSTR_PIF_DATA_ERR  12 /**< PIF data error during instruction fetch. */
#define XT_EXCCAUSE_LOAD_STORE_PIF_DATA 13 /**< PIF data error during load/store. */
#define XT_EXCCAUSE_INSTR_PIF_ADDR_ERR  14 /**< PIF address error during instruction fetch. */
#define XT_EXCCAUSE_LOAD_STORE_PIF_ADDR 15 /**< PIF address error during load/store. */
#define XT_EXCCAUSE_LOAD_PROHIBITED     28 /**< Load prohibited. */
#define XT_EXCCAUSE_STORE_PROHIBITED    29 /**< Store prohibited. */

#endif /* UC_ARCH_XTENSA_SPECREG_H */
