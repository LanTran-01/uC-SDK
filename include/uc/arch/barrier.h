/**
 * @file    barrier.h
 * @brief   Portable CPU memory and pipeline synchronization barriers.
 * @details Ensures deterministic ordering of MMIO register writes and
 *          instruction/data visibility across architectures.
 */

#ifndef UC_ARCH_BARRIER_H
#define UC_ARCH_BARRIER_H

#include <uc/sys/compiler.h>

#if defined(__XTENSA__)

/** @brief Order all prior MMIO/memory accesses before subsequent accesses (`memw`). */
UC_ALWAYS_INLINE void uc_arch_mem_barrier(void)
{
    __asm__ volatile("memw" ::: "memory");
}

/** @brief Synchronize instruction fetch pipeline after vector/cache updates (`isync`). */
UC_ALWAYS_INLINE void uc_arch_inst_barrier(void)
{
    __asm__ volatile("isync" ::: "memory");
}

/** @brief Synchronize data pipeline after special register updates (`dsync`). */
UC_ALWAYS_INLINE void uc_arch_data_barrier(void)
{
    __asm__ volatile("dsync" ::: "memory");
}

#else

/** @brief Compiler memory barrier fallback for host/generic targets. */
UC_ALWAYS_INLINE void uc_arch_mem_barrier(void)
{
    UC_BARRIER();
}

/** @brief Instruction barrier fallback for host/generic targets. */
UC_ALWAYS_INLINE void uc_arch_inst_barrier(void)
{
    UC_BARRIER();
}

/** @brief Data barrier fallback for host/generic targets. */
UC_ALWAYS_INLINE void uc_arch_data_barrier(void)
{
    UC_BARRIER();
}

#endif

#endif /* UC_ARCH_BARRIER_H */
