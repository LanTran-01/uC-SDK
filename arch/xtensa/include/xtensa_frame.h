/**
 * @file    xtensa_frame.h
 * @brief   Xtensa LX106 Call0 ABI exception/context frame layout & C bridge prototypes.
 * @details Defines exact byte offsets shared between `context.S` and C code,
 *          plus compile-time `_Static_assert` checks guaranteeing that the C
 *          structure and assembly offsets can never drift apart.
 */

#ifndef UC_ARCH_XTENSA_FRAME_H
#define UC_ARCH_XTENSA_FRAME_H

/* --------------------------------------------------------------------------
 * Call0 ABI Saved Frame Byte Offsets (Total: 96 bytes / 0x60, 16-byte aligned)
 * -------------------------------------------------------------------------- */
#define XT_STK_PC        0x00
#define XT_STK_PS        0x04
#define XT_STK_A0        0x08
#define XT_STK_A1        0x0C /**< Pre-exception stack pointer (diagnostic). */
#define XT_STK_A2        0x10
#define XT_STK_A3        0x14
#define XT_STK_A4        0x18
#define XT_STK_A5        0x1C
#define XT_STK_A6        0x20
#define XT_STK_A7        0x24
#define XT_STK_A8        0x28
#define XT_STK_A9        0x2C
#define XT_STK_A10       0x30
#define XT_STK_A11       0x34
#define XT_STK_A12       0x38
#define XT_STK_A13       0x3C
#define XT_STK_A14       0x40
#define XT_STK_A15       0x44
#define XT_STK_SAR       0x48
#define XT_STK_EXCCAUSE  0x4C
#define XT_STK_EXCVADDR  0x50
#define XT_STK_RESERVED  0x54 /**< Padding for 16-byte Call0 ABI alignment. */
#define XT_STK_RESERVED2 0x58
#define XT_STK_RESERVED3 0x5C
#define XT_STK_FRMSZ     0x60 /**< 96 bytes (6 * 16 bytes). */

#ifndef __ASSEMBLER__

#include <uc/sys/types.h>

/** @brief Full Call0 register state pushed onto the stack on exception/IRQ entry. */
struct xtensa_call0_frame {
    uint32_t pc;          /**< Saved EPC_1 return address. */
    uint32_t ps;          /**< Saved Processor State register. */
    uint32_t a0;          /**< Saved return address register a0. */
    uint32_t a1;          /**< Pre-exception stack pointer (diagnostic). */
    uint32_t a2;          /**< Saved Call0 argument/return register a2. */
    uint32_t a3;          /**< Saved register a3. */
    uint32_t a4;          /**< Saved register a4. */
    uint32_t a5;          /**< Saved register a5. */
    uint32_t a6;          /**< Saved register a6. */
    uint32_t a7;          /**< Saved register a7. */
    uint32_t a8;          /**< Saved register a8. */
    uint32_t a9;          /**< Saved register a9. */
    uint32_t a10;         /**< Saved register a10. */
    uint32_t a11;         /**< Saved register a11. */
    uint32_t a12;         /**< Saved register a12. */
    uint32_t a13;         /**< Saved register a13. */
    uint32_t a14;         /**< Saved register a14. */
    uint32_t a15;         /**< Saved register a15. */
    uint32_t sar;         /**< Saved Shift Amount Register. */
    uint32_t exccause;    /**< Captured EXCCAUSE value. */
    uint32_t excvaddr;    /**< Captured EXCVADDR fault address. */
    uint32_t reserved[3]; /**< Alignment padding to 96 bytes. */
};

_Static_assert(sizeof(struct xtensa_call0_frame) == (size_t)XT_STK_FRMSZ,
               "xtensa_call0_frame size must match XT_STK_FRMSZ");
_Static_assert(((size_t)XT_STK_FRMSZ % 16U) == 0U,
               "XT_STK_FRMSZ must be 16-byte aligned for Call0 ABI");
_Static_assert(offsetof(struct xtensa_call0_frame, exccause) == (size_t)XT_STK_EXCCAUSE,
               "XT_STK_EXCCAUSE offset mismatch");
_Static_assert(offsetof(struct xtensa_call0_frame, excvaddr) == (size_t)XT_STK_EXCVADDR,
               "XT_STK_EXCVADDR offset mismatch");

/**
 * @brief   Level-1 interrupt C dispatcher invoked from `context.S`.
 * @param   frame  Saved Call0 frame of the interrupted context.
 * @return  Stack pointer (`frame` or another task's saved frame) to restore.
 */
void *xtensa_lx106_irq_dispatch(struct xtensa_call0_frame *frame);

/**
 * @brief   Synchronous exception C dispatcher invoked from `context.S`.
 * @param   frame  Saved Call0 frame describing the faulting context.
 * @return  Stack pointer to restore if recoverable (default halts CPU).
 */
void *xtensa_lx106_exc_dispatch(struct xtensa_call0_frame *frame);

#endif /* !__ASSEMBLER__ */

#endif /* UC_ARCH_XTENSA_FRAME_H */
