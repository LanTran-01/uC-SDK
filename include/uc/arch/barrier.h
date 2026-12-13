#ifndef UC_ARCH_BARRIER_H
#define UC_ARCH_BARRIER_H

#include <uc/sys/compiler.h>

#if defined(__XTENSA__)
UC_ALWAYS_INLINE void uc_arch_mem_barrier(void)
{
    __asm__ volatile("memw" ::: "memory");
}

UC_ALWAYS_INLINE void uc_arch_inst_barrier(void)
{
    __asm__ volatile("isync" ::: "memory");
}

UC_ALWAYS_INLINE void uc_arch_data_barrier(void)
{
    __asm__ volatile("dsync" ::: "memory");
}
#else
UC_ALWAYS_INLINE void uc_arch_mem_barrier(void)  { UC_BARRIER(); }
UC_ALWAYS_INLINE void uc_arch_inst_barrier(void) { UC_BARRIER(); }
UC_ALWAYS_INLINE void uc_arch_data_barrier(void) { UC_BARRIER(); }
#endif

#endif /* UC_ARCH_BARRIER_H */
