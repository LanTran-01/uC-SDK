/**
 * @file    cpu.h
 * @brief   Portable CPU core control, cycle counter, and fault halt contract.
 * @details Implemented by each CPU core under `arch/<isa>/core/<core>/cpu.c`.
 */

#ifndef UC_ARCH_CPU_H
#define UC_ARCH_CPU_H

#include <uc/sys/compiler.h>
#include <uc/sys/types.h>

/**
 * @brief   Initialize CPU core registers, vector table base, and IRQ defaults.
 */
void uc_arch_cpu_init(void);

/**
 * @brief   Relocate the CPU exception/interrupt vector table base address.
 * @param   addr  Aligned base address of the vector table in memory.
 */
void uc_arch_set_vecbase(uintptr_t addr);

/**
 * @brief   Read the free-running 32-bit CPU cycle counter.
 * @return  Current cycle count (`CCOUNT` on Xtensa, `DWT->CYCCNT` on ARM).
 */
uint32_t uc_arch_cycle_count(void);

/**
 * @brief   Program the CPU internal cycle comparator (e.g., Xtensa `CCOMPARE0`).
 * @param   value  Target cycle count at which the timer interrupt fires.
 */
void uc_arch_cycle_compare_set(uint32_t value);

/**
 * @brief   Mask interrupts and halt the CPU indefinitely on fatal faults.
 */
UC_NORETURN void uc_arch_halt(void);

#endif /* UC_ARCH_CPU_H */
