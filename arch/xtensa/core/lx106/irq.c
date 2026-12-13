/**
 * @file    irq.c
 * @brief   Xtensa LX106 interrupt controller and Level-1 IRQ dispatcher.
 * @details Implements `include/uc/arch/irq.h` for the Xtensa LX106 core.
 *          All hot-path ISR functions are tagged `UC_IRAM_TEXT` and avoid
 *          libgcc calls so interrupts remain safe even when SPI flash cache
 *          is disabled during flash programming.
 */

#include <uc/arch/context.h>
#include <uc/arch/cpu.h>
#include <uc/arch/irq.h>
#include <uc/arch/sections.h>
#include <uc/sys/compiler.h>
#include <uc/sys/errno.h>
#include <uc/sys/types.h>

#include "xtensa_asm.h"
#include "xtensa_frame.h"
#include "xtensa_specreg.h"

/** @brief Per-line registered ISR callback entry. */
struct xtensa_irq_entry {
    uc_irq_handler_t handler; /**< Registered C callback, or NULL if unbound. */
    void            *arg;     /**< User context pointer passed to `handler`. */
};

static struct xtensa_irq_entry s_irq_table[XT_LX106_NUM_INTERRUPTS];

/**
 * @brief   Check whether a CPU interrupt line is valid and maskable on LX106.
 * @param   irq  CPU interrupt line number.
 * @return  `true` if `irq` is in range [0..13] (excluding NMI line 14).
 */
static bool xtensa_irq_is_valid(uint32_t irq)
{
    return (irq < XT_LX106_NUM_INTERRUPTS) && (irq != XT_LX106_IRQ_NMI);
}

UC_IRAM_TEXT uc_irq_key_t uc_arch_irq_lock(void)
{
    return xtensa_rsil_15();
}

UC_IRAM_TEXT void uc_arch_irq_unlock(uc_irq_key_t key)
{
    xtensa_set_ps(key);
    xtensa_rsync();
}

uc_err_t uc_arch_irq_register(uint32_t irq, uc_irq_handler_t handler, void *arg)
{
    uc_err_t rc = -UC_EINVAL;

    if (xtensa_irq_is_valid(irq) && (handler != NULL)) {
        uc_irq_key_t key = uc_arch_irq_lock();
        s_irq_table[irq].handler = handler;
        s_irq_table[irq].arg = arg;
        uc_arch_irq_unlock(key);
        rc = UC_OK;
    }

    return rc;
}

uc_err_t uc_arch_irq_unregister(uint32_t irq)
{
    uc_err_t rc = -UC_EINVAL;

    if (xtensa_irq_is_valid(irq)) {
        uc_irq_key_t key = uc_arch_irq_lock();
        uc_arch_irq_disable(irq);
        s_irq_table[irq].handler = NULL;
        s_irq_table[irq].arg = NULL;
        uc_arch_irq_unlock(key);
        rc = UC_OK;
    }

    return rc;
}

UC_IRAM_TEXT void uc_arch_irq_enable(uint32_t irq)
{
    if (xtensa_irq_is_valid(irq)) {
        uc_irq_key_t key = uc_arch_irq_lock();
        uint32_t mask = xtensa_get_intenable();
        mask |= (1UL << irq);
        xtensa_set_intenable(mask);
        xtensa_esync();
        uc_arch_irq_unlock(key);
    }
}

UC_IRAM_TEXT void uc_arch_irq_disable(uint32_t irq)
{
    if (xtensa_irq_is_valid(irq)) {
        uc_irq_key_t key = uc_arch_irq_lock();
        uint32_t mask = xtensa_get_intenable();
        mask &= ~(1UL << irq);
        xtensa_set_intenable(mask);
        xtensa_esync();
        uc_arch_irq_unlock(key);
    }
}

UC_IRAM_TEXT void uc_arch_irq_trigger_soft(void)
{
    xtensa_set_intset(1UL << XT_LX106_IRQ_SOFT);
    xtensa_esync();
}

UC_IRAM_TEXT void uc_arch_wait_for_irq(void)
{
    xtensa_waiti_0();
}

UC_WEAK UC_IRAM_TEXT void *uc_arch_on_irq_exit(void *current_sp, bool yield_requested)
{
    (void)yield_requested;
    return current_sp;
}

UC_IRAM_TEXT void *xtensa_lx106_irq_dispatch(struct xtensa_call0_frame *frame)
{
    uint32_t pending = xtensa_get_interrupt() & xtensa_get_intenable();
    bool yield_requested = false;

    /* Mask out NMI (serviced by Level-3 vector, never Level-1 dispatch) */
    pending &= ~(1UL << XT_LX106_IRQ_NMI);

    /*
     * Scan pending bits in pure C without calling libgcc __ctzsi2 because
     * LX106 lacks the NSA instruction and libgcc helpers may reside in IROM.
     */
    for (uint32_t irq = 0U; (pending != 0U) && (irq < XT_LX106_NUM_INTERRUPTS); ++irq) {
        uint32_t bit = (1UL << irq);
        if ((pending & bit) != 0U) {
            pending &= ~bit;

            if ((bit & XT_LX106_IRQ_CLEARABLE_MASK) != 0U) {
                xtensa_set_intclear(bit);
                xtensa_esync();
            }

            if (irq == XT_LX106_IRQ_SOFT) {
                yield_requested = true;
            }

            uc_irq_handler_t handler = s_irq_table[irq].handler;
            if (handler != NULL) {
                handler(irq, s_irq_table[irq].arg);
            }
        }
    }

    return uc_arch_on_irq_exit(frame, yield_requested);
}

UC_WEAK UC_IRAM_TEXT void *xtensa_lx106_exc_dispatch(struct xtensa_call0_frame *frame)
{
    (void)frame;
    uc_arch_halt();
}
