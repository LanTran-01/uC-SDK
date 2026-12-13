/**
 * @file    irq.h
 * @brief   Portable CPU interrupt masking, registration, and idle contract.
 * @details Implemented by each CPU core under `arch/<isa>/core/<core>/irq.c`.
 *          Higher layers (`driver/`, `rtos/`, `app/`) include only this header.
 */

#ifndef UC_ARCH_IRQ_H
#define UC_ARCH_IRQ_H

#include <uc/sys/types.h>

/**
 * @brief   Interrupt service routine (ISR) callback signature.
 * @param   irq   Hardware IRQ line number that triggered.
 * @param   arg   Opaque user/driver context pointer supplied at registration.
 */
typedef void (*uc_irq_handler_t)(uint32_t irq, void *arg);

/**
 * @brief   Enter a nestable critical section by masking all maskable IRQs.
 * @return  Opaque interrupt-state key to restore via uc_arch_irq_unlock().
 */
uc_irq_key_t uc_arch_irq_lock(void);

/**
 * @brief   Leave a critical section by restoring a saved interrupt key.
 * @param   key   Value previously returned by uc_arch_irq_lock().
 */
void uc_arch_irq_unlock(uc_irq_key_t key);

/**
 * @brief   Attach a C callback handler to a CPU interrupt line.
 * @param   irq      CPU interrupt line number.
 * @param   handler  Non-NULL ISR function pointer (must be IRAM-safe on ESP8266).
 * @param   arg      Optional context pointer passed to `handler`.
 * @return  `UC_OK` on success, or `-UC_EINVAL` if parameters are invalid.
 */
uc_err_t uc_arch_irq_register(uint32_t irq, uc_irq_handler_t handler, void *arg);

/**
 * @brief   Disable and detach any handler bound to a CPU interrupt line.
 * @param   irq   CPU interrupt line number.
 * @return  `UC_OK` on success, or `-UC_EINVAL` if `irq` is out of range.
 */
uc_err_t uc_arch_irq_unregister(uint32_t irq);

/**
 * @brief   Enable (unmask) a specific CPU interrupt line.
 * @param   irq   CPU interrupt line number.
 */
void uc_arch_irq_enable(uint32_t irq);

/**
 * @brief   Disable (mask) a specific CPU interrupt line.
 * @param   irq   CPU interrupt line number.
 */
void uc_arch_irq_disable(uint32_t irq);

/**
 * @brief   Trigger the architecture's software interrupt line (used for yield).
 */
void uc_arch_irq_trigger_soft(void);

/**
 * @brief   Place the CPU into low-power idle until the next interrupt arrives.
 */
void uc_arch_wait_for_irq(void);

#endif /* UC_ARCH_IRQ_H */
