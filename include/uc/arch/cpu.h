#ifndef UC_ARCH_CPU_H
#define UC_ARCH_CPU_H

#include <uc/sys/compiler.h>
#include <uc/sys/types.h>

/* Initialize CPU core state (vector table base, processor status mode) */
void uc_arch_cpu_init(void);

/* Relocate exception/interrupt vector table base address */
void uc_arch_set_vecbase(uintptr_t addr);

/* Read free-running CPU cycle counter (CCOUNT on Xtensa, DWT on ARM) */
uint32_t uc_arch_cycle_count(void);

/* Program CPU internal cycle comparator (CCOMPARE0 on Xtensa) */
void uc_arch_cycle_compare_set(uint32_t value);

/* Halt CPU on unrecoverable fault */
UC_NORETURN void uc_arch_halt(void);

#endif /* UC_ARCH_CPU_H */
