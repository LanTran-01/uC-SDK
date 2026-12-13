/**
 * @file    context.h
 * @brief   Portable RTOS context-switching contract implemented by `arch/`.
 * @details Keeps `rtos/uc_rtos/` architecture-independent by delegating stack
 *          frame construction, first-task launch, and deferred yield strictly
 *          to these primitives.
 */

#ifndef UC_ARCH_CONTEXT_H
#define UC_ARCH_CONTEXT_H

#include <uc/sys/compiler.h>
#include <uc/sys/types.h>

/**
 * @brief   RTOS task entry function signature.
 * @param   arg   Opaque argument passed to the task at creation time.
 */
typedef void (*uc_task_entry_t)(void *arg);

/**
 * @brief   Build an initial synthetic exception frame on a new task's stack.
 * @details Aligns `stack_top` down to the architecture ABI boundary and writes
 *          initial register state so restoring the frame enters `entry(arg)`.
 * @param   stack_top  Highest byte address (exclusive) of the task stack buffer.
 * @param   entry      Task entry function pointer.
 * @param   arg        Argument delivered to `entry`.
 * @return  Initial stack pointer pointing to the prepared context frame.
 */
void *uc_arch_stack_init(void *stack_top, uc_task_entry_t entry, void *arg);

/**
 * @brief   Switch to `first_sp`, restore its frame, enable IRQs, and run task.
 * @param   first_sp   Stack pointer previously returned by uc_arch_stack_init().
 */
UC_NORETURN void uc_arch_start_first_task(void *first_sp);

/**
 * @brief   Request a deferred context switch via software interrupt / PendSV.
 */
void uc_arch_yield(void);

/**
 * @brief   Fallback trap invoked if an RTOS task function unexpectedly returns.
 * @details Weakly defined by the CPU core; may be overridden by the RTOS.
 */
UC_NORETURN void uc_arch_task_exit_trap(void);

/**
 * @brief   Weak RTOS preemption hook invoked at the end of Level-1 IRQ dispatch.
 * @param   current_sp       Saved exception frame pointer of interrupted task.
 * @param   yield_requested  `true` if a software yield interrupt was serviced.
 * @return  `current_sp` to resume the same task, or another task's saved SP
 *          to perform an immediate context switch on exception return.
 */
void *uc_arch_on_irq_exit(void *current_sp, bool yield_requested);

#endif /* UC_ARCH_CONTEXT_H */
