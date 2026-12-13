#ifndef UC_ARCH_XTENSA_ASM_H
#define UC_ARCH_XTENSA_ASM_H

#ifndef __ASSEMBLER__

#include <uc/sys/compiler.h>
#include <uc/sys/types.h>

#include "xtensa_specreg.h"

/* Read Xtensa Special Register (reg must be a compile-time constant) */
#define xtensa_rsr(sr)                                                     \
    ({                                                                     \
        uint32_t _val;                                                     \
        __asm__ volatile("rsr %0, " UC_STRINGIFY(sr) : "=a"(_val));        \
        _val;                                                              \
    })

/* Write Xtensa Special Register (reg must be a compile-time constant) */
#define xtensa_wsr(sr, val)                                                \
    do {                                                                   \
        uint32_t _v = (uint32_t)(val);                                     \
        __asm__ volatile("wsr %0, " UC_STRINGIFY(sr) :: "a"(_v) : "memory"); \
    } while (0)

/* Exchange Xtensa Special Register */
#define xtensa_xsr(sr, val)                                                \
    ({                                                                     \
        uint32_t _v = (uint32_t)(val);                                     \
        __asm__ volatile("xsr %0, " UC_STRINGIFY(sr) : "+a"(_v) :: "memory"); \
        _v;                                                                \
    })

/* Read and Set Interrupt Level (level must be immediate 0..15) */
#define xtensa_rsil(level)                                                 \
    ({                                                                     \
        uint32_t _old_ps;                                                  \
        __asm__ volatile("rsil %0, " UC_STRINGIFY(level)                   \
                         : "=a"(_old_ps) :: "memory");                     \
        _old_ps;                                                           \
    })

/* Wait for Interrupt at given interrupt level (immediate 0..15) */
#define xtensa_waiti(level)                                                \
    __asm__ volatile("waiti " UC_STRINGIFY(level) ::: "memory")

UC_ALWAYS_INLINE void xtensa_isync(void)
{
    __asm__ volatile("isync" ::: "memory");
}

UC_ALWAYS_INLINE void xtensa_dsync(void)
{
    __asm__ volatile("dsync" ::: "memory");
}

UC_ALWAYS_INLINE void xtensa_esync(void)
{
    __asm__ volatile("esync" ::: "memory");
}

UC_ALWAYS_INLINE void xtensa_rsync(void)
{
    __asm__ volatile("rsync" ::: "memory");
}

UC_ALWAYS_INLINE void xtensa_memw(void)
{
    __asm__ volatile("memw" ::: "memory");
}

#endif /* !__ASSEMBLER__ */

#endif /* UC_ARCH_XTENSA_ASM_H */
