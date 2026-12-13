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

struct xtensa_irq_entry {
    uc_irq_handler_t handler;
    void *arg;
};

static struct xtensa_irq_entry s_irq_table[XT_LX106_NUM_INTERRUPTS];

UC_IRAM_TEXT uc_irq_key_t uc_arch_irq_lock(void)
{
    return xtensa_rsil(15);
}

UC_IRAM_TEXT void uc_arch_irq_unlock(uc_irq_key_t key)
{
    xtensa_wsr(XT_SR_PS, key);
    xtensa_rsync();
}

int uc_arch_irq_register(uint32_t irq, uc_irq_handler_t handler, void *arg)
{
    if (irq >= XT_LX106_NUM_INTERRUPTS || irq == XT_LX106_IRQ_NMI || handler == NULL) {
        return -UC_EINVAL;
    }

    uc_irq_key_t key = uc_arch_irq_lock();
    s_irq_table[irq].handler = handler;
    s_irq_table[irq].arg = arg;
    uc_arch_irq_unlock(key);

    return UC_OK;
}

int uc_arch_irq_unregister(uint32_t irq)
{
    if (irq >= XT_LX106_NUM_INTERRUPTS || irq == XT_LX106_IRQ_NMI) {
        return -UC_EINVAL;
    }

    uc_irq_key_t key = uc_arch_irq_lock();
    uc_arch_irq_disable(irq);
    s_irq_table[irq].handler = NULL;
    s_irq_table[irq].arg = NULL;
    uc_arch_irq_unlock(key);

    return UC_OK;
}

UC_IRAM_TEXT void uc_arch_irq_enable(uint32_t irq)
{
    if (irq >= XT_LX106_NUM_INTERRUPTS || irq == XT_LX106_IRQ_NMI) {
        return;
    }

    uc_irq_key_t key = uc_arch_irq_lock();
    uint32_t mask = xtensa_rsr(XT_SR_INTENABLE);
    mask |= (1U << irq);
    xtensa_wsr(XT_SR_INTENABLE, mask);
    xtensa_esync();
    uc_arch_irq_unlock(key);
}

UC_IRAM_TEXT void uc_arch_irq_disable(uint32_t irq)
{
    if (irq >= XT_LX106_NUM_INTERRUPTS || irq == XT_LX106_IRQ_NMI) {
        return;
    }

    uc_irq_key_t key = uc_arch_irq_lock();
    uint32_t mask = xtensa_rsr(XT_SR_INTENABLE);
    mask &= ~(1U << irq);
    xtensa_wsr(XT_SR_INTENABLE, mask);
    xtensa_esync();
    uc_arch_irq_unlock(key);
}

UC_IRAM_TEXT void uc_arch_irq_trigger_soft(void)
{
    xtensa_wsr(XT_SR_INTSET, (1U << XT_LX106_IRQ_SOFT));
    xtensa_esync();
}

UC_IRAM_TEXT void uc_arch_wait_for_irq(void)
{
    xtensa_waiti(0);
}

UC_WEAK UC_IRAM_TEXT void *uc_arch_on_irq_exit(void *current_sp, bool yield_requested)
{
    (void)yield_requested;
    return current_sp;
}

/*
 * Called from context.S on EXCCAUSE == XT_EXCCAUSE_LEVEL1_INTERRUPT.
 * Returns the stack pointer (saved frame) to restore via _xt_restore_context.
 */
UC_IRAM_TEXT void *xtensa_lx106_irq_dispatch(struct xtensa_call0_frame *frame)
{
    uint32_t pending = xtensa_rsr(XT_SR_INTERRUPT) & xtensa_rsr(XT_SR_INTENABLE);
    bool yield_requested = false;

    /* Mask out NMI (handled on Level-3 vector) */
    pending &= ~(1U << XT_LX106_IRQ_NMI);

    /*
     * Scan pending bits without calling libgcc __ctzsi2 (LX106 lacks NSA,
     * so libgcc helper could live in flash IROM and fault if cache is off).
     */
    for (uint32_t irq = 0U; pending != 0U && irq < XT_LX106_NUM_INTERRUPTS; ++irq) {
        uint32_t bit = (1U << irq);
        if ((pending & bit) == 0U) {
            continue;
        }
        pending &= ~bit;

        if ((bit & XT_LX106_IRQ_CLEARABLE_MASK) != 0U) {
            xtensa_wsr(XT_SR_INTCLEAR, bit);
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

    return uc_arch_on_irq_exit(frame, yield_requested);
}

/*
 * Default synchronous exception handler (illegal instruction, load/store
 * alignment error, div-by-zero, etc.). Weak so a board/debug console can
 * override it with a full register crash dump.
 */
UC_WEAK UC_IRAM_TEXT void *xtensa_lx106_exc_dispatch(struct xtensa_call0_frame *frame)
{
    (void)frame;
    uc_arch_halt();
}
