#ifndef UC_ARCH_IRQ_H
#define UC_ARCH_IRQ_H

#include <uc/sys/types.h>

typedef void (*uc_irq_handler_t)(uint32_t irq, void *arg);

/*
 * Nestable global interrupt masking primitives.
 * uc_arch_irq_lock() masks all maskable interrupts and returns the previous
 * interrupt state; pass that key back to uc_arch_irq_unlock().
 */
uc_irq_key_t uc_arch_irq_lock(void);
void uc_arch_irq_unlock(uc_irq_key_t key);

/* Per-line CPU interrupt control */
int uc_arch_irq_register(uint32_t irq, uc_irq_handler_t handler, void *arg);
int uc_arch_irq_unregister(uint32_t irq);
void uc_arch_irq_enable(uint32_t irq);
void uc_arch_irq_disable(uint32_t irq);

/* Trigger/clear software-generated interrupt line */
void uc_arch_irq_trigger_soft(void);

/* Put CPU into low-power idle until the next interrupt arrives */
void uc_arch_wait_for_irq(void);

#endif /* UC_ARCH_IRQ_H */
