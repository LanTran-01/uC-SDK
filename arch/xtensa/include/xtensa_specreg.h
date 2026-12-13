#ifndef UC_ARCH_XTENSA_SPECREG_H
#define UC_ARCH_XTENSA_SPECREG_H

/*
 * Xtensa ISA Special Register Numbers (shared across Xtensa cores,
 * verified against Diamond 106Micro / LX106 used in ESP8266).
 */
#define XT_SR_SAR        3   /* Shift Amount Register */
#define XT_SR_LITBASE    5   /* Literal Base Register */
#define XT_SR_EPC_1      177 /* Exception Program Counter (Level 1) */
#define XT_SR_EPC_2      178 /* Exception Program Counter (Level 2 / Debug) */
#define XT_SR_EPC_3      179 /* Exception Program Counter (Level 3 / NMI) */
#define XT_SR_EPS_2      194 /* Exception Processor State (Level 2) */
#define XT_SR_EPS_3      195 /* Exception Processor State (Level 3) */
#define XT_SR_EXCSAVE_1  209 /* Exception Save Register (Level 1) */
#define XT_SR_EXCSAVE_2  210 /* Exception Save Register (Level 2) */
#define XT_SR_EXCSAVE_3  211 /* Exception Save Register (Level 3) */
#define XT_SR_INTERRUPT  226 /* Pending Interrupts (Read) */
#define XT_SR_INTSET     226 /* Trigger Software Interrupts (Write) */
#define XT_SR_INTCLEAR   227 /* Clear Edge/Software Interrupts (Write) */
#define XT_SR_INTENABLE  228 /* Interrupt Enable Mask */
#define XT_SR_PS         230 /* Processor State */
#define XT_SR_VECBASE    231 /* Relocatable Vector Table Base (256-byte aligned) */
#define XT_SR_EXCCAUSE   232 /* General Exception Cause */
#define XT_SR_DEBUGCAUSE 233 /* Debug Exception Cause */
#define XT_SR_CCOUNT     234 /* 32-bit CPU Cycle Counter */
#define XT_SR_PRID       235 /* Processor ID */
#define XT_SR_ICOUNT     236 /* Instruction Counter */
#define XT_SR_EXCVADDR   238 /* Exception Virtual/Fault Address */
#define XT_SR_CCOMPARE_0 240 /* Cycle Counter Comparator 0 */

/* Processor State (PS) bitfields for LX106 (Call0 ABI, no windowed regs) */
#define XT_PS_INTLEVEL_MASK  0x0000000F
#define XT_PS_INTLEVEL_SHIFT 0
#define XT_PS_INTLEVEL(lvl)  (((lvl) & 0x0F) << XT_PS_INTLEVEL_SHIFT)
#define XT_PS_EXCM           0x00000010 /* Exception Mode (masks <= EXCM_LEVEL) */
#define XT_PS_UM             0x00000020 /* User Vector Mode (1 = UserExceptionVector) */

/* LX106 Vector Table Offsets relative to VECBASE (256-byte aligned) */
#define XT_LX106_VECOFS_DEBUG      0x00000010 /* Level-2 / Debug Exception */
#define XT_LX106_VECOFS_NMI        0x00000020 /* Level-3 / NMI Exception */
#define XT_LX106_VECOFS_KERNEL     0x00000030 /* Kernel Exception (PS.UM == 0) */
#define XT_LX106_VECOFS_USER       0x00000050 /* User Exception & L1 IRQ (PS.UM == 1) */
#define XT_LX106_VECOFS_DOUBLEEXC  0x00000070 /* Double Exception (fault while PS.EXCM == 1) */

/* LX106 Interrupt Architecture Constants */
#define XT_LX106_NUM_INTERRUPTS    15         /* Interrupt lines 0..14 */
#define XT_LX106_EXCM_LEVEL        1          /* Max level masked by PS.EXCM */
#define XT_LX106_IRQ_CCOMPARE0     6          /* Internal timer (CCOMPARE0 == CCOUNT) */
#define XT_LX106_IRQ_SOFT          7          /* Software interrupt (used for RTOS yield) */
#define XT_LX106_IRQ_NMI           14         /* Non-maskable interrupt (Level 3) */

/*
 * Interrupts on LX106 that are edge-triggered or software-triggered and can be
 * cleared via INTCLEAR (bit 6 = CCOMPARE0 timer is cleared by writing CCOMPARE0;
 * bit 7 = software IRQ; bit 8 = WDT/edge; bit 10 = edge).
 */
#define XT_LX106_IRQ_CLEARABLE_MASK ((1U << 7) | (1U << 8) | (1U << 10))

/* General Exception Causes (EXCCAUSE) */
#define XT_EXCCAUSE_ILLEGAL             0  /* Illegal instruction */
#define XT_EXCCAUSE_SYSCALL             1  /* SYSCALL instruction */
#define XT_EXCCAUSE_INSTR_FETCH_ERROR   2  /* Instruction fetch error */
#define XT_EXCCAUSE_LOAD_STORE_ERROR    3  /* Load/store error (e.g. unaligned IRAM/IROM) */
#define XT_EXCCAUSE_LEVEL1_INTERRUPT    4  /* Level-1 interrupt */
#define XT_EXCCAUSE_ALLOCA              5  /* Stack extension assist (unused on Call0) */
#define XT_EXCCAUSE_INTEGER_DIV_ZERO    6  /* Integer divide by zero */
#define XT_EXCCAUSE_PRIVILEGED          8  /* Privileged instruction */
#define XT_EXCCAUSE_LOAD_STORE_ALIGN    9  /* Load/store alignment fault */
#define XT_EXCCAUSE_INSTR_PIF_DATA_ERR  12 /* PIF data error during instruction fetch */
#define XT_EXCCAUSE_LOAD_STORE_PIF_DATA 13 /* PIF data error during load/store */
#define XT_EXCCAUSE_INSTR_PIF_ADDR_ERR  14 /* PIF address error during instruction fetch */
#define XT_EXCCAUSE_LOAD_STORE_PIF_ADDR 15 /* PIF address error during load/store */
#define XT_EXCCAUSE_LOAD_PROHIBITED     28 /* Load prohibited */
#define XT_EXCCAUSE_STORE_PROHIBITED    29 /* Store prohibited */

#endif /* UC_ARCH_XTENSA_SPECREG_H */
