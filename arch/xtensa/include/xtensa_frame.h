#ifndef UC_ARCH_XTENSA_FRAME_H
#define UC_ARCH_XTENSA_FRAME_H

/*
 * Xtensa LX106 Call0 ABI Exception & RTOS Context Frame
 *
 * Total size is 96 bytes (0x60), maintaining the 16-byte stack alignment
 * required by the Xtensa Call0 ABI.
 */
#define XT_STK_PC        0x00
#define XT_STK_PS        0x04
#define XT_STK_A0        0x08
#define XT_STK_A1        0x0C /* Pre-exception SP (informational / crash dump) */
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
#define XT_STK_RESERVED  0x54 /* Padding for 16-byte ABI alignment */
#define XT_STK_RESERVED2 0x58
#define XT_STK_RESERVED3 0x5C
#define XT_STK_FRMSZ     0x60 /* 96 bytes (6 * 16 bytes) */

#ifndef __ASSEMBLER__

#include <uc/sys/types.h>

struct xtensa_call0_frame {
    uint32_t pc;
    uint32_t ps;
    uint32_t a0;
    uint32_t a1;
    uint32_t a2;
    uint32_t a3;
    uint32_t a4;
    uint32_t a5;
    uint32_t a6;
    uint32_t a7;
    uint32_t a8;
    uint32_t a9;
    uint32_t a10;
    uint32_t a11;
    uint32_t a12;
    uint32_t a13;
    uint32_t a14;
    uint32_t a15;
    uint32_t sar;
    uint32_t exccause;
    uint32_t excvaddr;
    uint32_t reserved[3];
};

_Static_assert(sizeof(struct xtensa_call0_frame) == XT_STK_FRMSZ,
               "xtensa_call0_frame size must match XT_STK_FRMSZ");
_Static_assert((XT_STK_FRMSZ % 16U) == 0U,
               "XT_STK_FRMSZ must be 16-byte aligned for Call0 ABI");
_Static_assert(offsetof(struct xtensa_call0_frame, exccause) == XT_STK_EXCCAUSE,
               "XT_STK_EXCCAUSE offset mismatch");
_Static_assert(offsetof(struct xtensa_call0_frame, excvaddr) == XT_STK_EXCVADDR,
               "XT_STK_EXCVADDR offset mismatch");

#endif /* !__ASSEMBLER__ */

#endif /* UC_ARCH_XTENSA_FRAME_H */
