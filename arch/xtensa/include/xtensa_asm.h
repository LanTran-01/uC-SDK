/**
 * @file    xtensa_asm.h
 * @brief   MISRA-compliant inline assembly wrappers for Xtensa special registers.
 * @details Replaces GNU statement-expression macros (`({ ... })`) with typed
 *          `static inline` functions (MISRA C:2012 Rule 1.2 / Dir 4.3) so all
 *          Xtensa special register accesses are isolated in this single header.
 */

#ifndef UC_ARCH_XTENSA_ASM_H
#define UC_ARCH_XTENSA_ASM_H

#ifndef __ASSEMBLER__

#include <uc/sys/compiler.h>
#include <uc/sys/types.h>

#include "xtensa_specreg.h"

/** @brief Read Processor State register (`PS`). */
UC_ALWAYS_INLINE uint32_t xtensa_get_ps(void)
{
    uint32_t val = 0U;
    __asm__ volatile("rsr %0, " UC_STRINGIFY(XT_SR_PS) : "=a"(val));
    return val;
}

/** @brief Write Processor State register (`PS`). */
UC_ALWAYS_INLINE void xtensa_set_ps(uint32_t val)
{
    __asm__ volatile("wsr %0, " UC_STRINGIFY(XT_SR_PS) :: "a"(val) : "memory");
}

/** @brief Read Interrupt Enable bitmask (`INTENABLE`). */
UC_ALWAYS_INLINE uint32_t xtensa_get_intenable(void)
{
    uint32_t val = 0U;
    __asm__ volatile("rsr %0, " UC_STRINGIFY(XT_SR_INTENABLE) : "=a"(val));
    return val;
}

/** @brief Write Interrupt Enable bitmask (`INTENABLE`). */
UC_ALWAYS_INLINE void xtensa_set_intenable(uint32_t val)
{
    __asm__ volatile("wsr %0, " UC_STRINGIFY(XT_SR_INTENABLE) :: "a"(val) : "memory");
}

/** @brief Read pending interrupt bitmask (`INTERRUPT`). */
UC_ALWAYS_INLINE uint32_t xtensa_get_interrupt(void)
{
    uint32_t val = 0U;
    __asm__ volatile("rsr %0, " UC_STRINGIFY(XT_SR_INTERRUPT) : "=a"(val));
    return val;
}

/** @brief Trigger software interrupt bitmask (`INTSET`). */
UC_ALWAYS_INLINE void xtensa_set_intset(uint32_t val)
{
    __asm__ volatile("wsr %0, " UC_STRINGIFY(XT_SR_INTSET) :: "a"(val) : "memory");
}

/** @brief Clear edge/software interrupt bitmask (`INTCLEAR`). */
UC_ALWAYS_INLINE void xtensa_set_intclear(uint32_t val)
{
    __asm__ volatile("wsr %0, " UC_STRINGIFY(XT_SR_INTCLEAR) :: "a"(val) : "memory");
}

/** @brief Set relocatable vector table base address (`VECBASE`). */
UC_ALWAYS_INLINE void xtensa_set_vecbase(uint32_t val)
{
    __asm__ volatile("wsr %0, " UC_STRINGIFY(XT_SR_VECBASE) :: "a"(val) : "memory");
}

/** @brief Read 32-bit free-running CPU cycle counter (`CCOUNT`). */
UC_ALWAYS_INLINE uint32_t xtensa_get_ccount(void)
{
    uint32_t val = 0U;
    __asm__ volatile("rsr %0, " UC_STRINGIFY(XT_SR_CCOUNT) : "=a"(val));
    return val;
}

/** @brief Write CPU cycle comparator 0 (`CCOMPARE_0`). */
UC_ALWAYS_INLINE void xtensa_set_ccompare0(uint32_t val)
{
    __asm__ volatile("wsr %0, " UC_STRINGIFY(XT_SR_CCOMPARE_0) :: "a"(val) : "memory");
}

/**
 * @brief   Atomically raise interrupt level to 15 (mask all maskable IRQs).
 * @return  Previous `PS` register value for later restoration.
 */
UC_ALWAYS_INLINE uint32_t xtensa_rsil_15(void)
{
    uint32_t old_ps = 0U;
    __asm__ volatile("rsil %0, 15" : "=a"(old_ps) :: "memory");
    return old_ps;
}

/** @brief Halt CPU until any interrupt arrives (sets `INTLEVEL = 0`). */
UC_ALWAYS_INLINE void xtensa_waiti_0(void)
{
    __asm__ volatile("waiti 0" ::: "memory");
}

/** @brief Halt CPU with all maskable interrupts disabled (`INTLEVEL = 15`). */
UC_ALWAYS_INLINE void xtensa_waiti_15(void)
{
    __asm__ volatile("waiti 15" ::: "memory");
}

/** @brief Instruction fetch synchronization barrier (`isync`). */
UC_ALWAYS_INLINE void xtensa_isync(void)
{
    __asm__ volatile("isync" ::: "memory");
}

/** @brief Data pipeline synchronization barrier (`dsync`). */
UC_ALWAYS_INLINE void xtensa_dsync(void)
{
    __asm__ volatile("dsync" ::: "memory");
}

/** @brief Exception/interrupt state synchronization barrier (`esync`). */
UC_ALWAYS_INLINE void xtensa_esync(void)
{
    __asm__ volatile("esync" ::: "memory");
}

/** @brief Special-register read synchronization barrier (`rsync`). */
UC_ALWAYS_INLINE void xtensa_rsync(void)
{
    __asm__ volatile("rsync" ::: "memory");
}

/** @brief Memory ordering barrier (`memw`). */
UC_ALWAYS_INLINE void xtensa_memw(void)
{
    __asm__ volatile("memw" ::: "memory");
}

#endif /* !__ASSEMBLER__ */

#endif /* UC_ARCH_XTENSA_ASM_H */
