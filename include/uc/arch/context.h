#ifndef UC_ARCH_CONTEXT_H
#define UC_ARCH_CONTEXT_H

#include <uc/sys/compiler.h>
#include <uc/sys/types.h>

typedef void (*uc_task_entry_t)(void *arg);

/*
 * Initialize a synthetic exception/context frame at the top of a task's stack
 * so uc_arch_start_first_task() or an interrupt context switch can enter
 * `entry(arg)` directly.
 *
 * Returns the initial stack pointer (aligned to the architecture ABI).
 */
void *uc_arch_stack_init(void *stack_top, uc_task_entry_t entry, void *arg);

/*
 * Load `first_sp`, restore its initial register frame, enable interrupts, and
 * jump into the first task. Never returns.
 */
UC_NORETURN void uc_arch_start_first_task(void *first_sp);

/* Request a deferred context switch (software IRQ / PendSV) */
void uc_arch_yield(void);

/*
 * Weak RTOS hook called at the end of Level-1 IRQ dispatch.
 *
 * - `current_sp`: saved exception frame pointer of the interrupted context.
 * - `yield_requested`: true if a software yield IRQ was serviced.
 *
 * Return `current_sp` to resume the interrupted context, or return another
 * task's saved stack pointer to perform a context switch.
 */
void *uc_arch_on_irq_exit(void *current_sp, bool yield_requested);

#endif /* UC_ARCH_CONTEXT_H */
