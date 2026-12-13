#include <uc/arch/context.h>
#include <uc/arch/cpu.h>
#include <uc/arch/irq.h>
#include <uc/arch/sections.h>
#include <uc/sys/compiler.h>
#include <uc/sys/types.h>

#include "xtensa_asm.h"
#include "xtensa_frame.h"
#include "xtensa_specreg.h"

/* Defined in vectors.S (.iram.vectors, 256-byte aligned) */
extern char _xt_vecbase[];

UC_IRAM_TEXT void uc_arch_set_vecbase(uintptr_t addr)
{
    xtensa_wsr(XT_SR_VECBASE, (uint32_t)addr);
    xtensa_isync();
}

UC_IRAM_TEXT void uc_arch_cpu_init(void)
{
    /* Mask all CPU interrupts and clear pending software/edge lines */
    xtensa_wsr(XT_SR_INTENABLE, 0U);
    xtensa_wsr(XT_SR_INTCLEAR, XT_LX106_IRQ_CLEARABLE_MASK);
    xtensa_esync();

    /* Point VECBASE to our IRAM vector table */
    uc_arch_set_vecbase((uintptr_t)_xt_vecbase);

    /*
     * Select User Vector Mode (PS.UM = 1) so Level-1 interrupts route to
     * UserExceptionVector (+0x50), while keeping interrupts masked (INTLEVEL=15)
     * until board/RTOS init explicitly unmasks them.
     */
    xtensa_wsr(XT_SR_PS, XT_PS_UM | XT_PS_INTLEVEL(15));
    xtensa_rsync();

    /* Pre-enable software interrupt line so uc_arch_yield() is always armed */
    xtensa_wsr(XT_SR_INTENABLE, (1U << XT_LX106_IRQ_SOFT));
    xtensa_esync();
}

UC_IRAM_TEXT uint32_t uc_arch_cycle_count(void)
{
    return xtensa_rsr(XT_SR_CCOUNT);
}

UC_IRAM_TEXT void uc_arch_cycle_compare_set(uint32_t value)
{
    xtensa_wsr(XT_SR_CCOMPARE_0, value);
    xtensa_esync();
}

UC_NORETURN UC_IRAM_TEXT void uc_arch_halt(void)
{
    (void)xtensa_rsil(15);
    for (;;) {
        xtensa_waiti(15);
    }
}

UC_WEAK UC_NORETURN UC_IRAM_TEXT void uc_arch_task_exit_trap(void)
{
    uc_arch_halt();
}

void *uc_arch_stack_init(void *stack_top, uc_task_entry_t entry, void *arg)
{
    uintptr_t aligned_top = UC_ALIGN_DOWN((uintptr_t)stack_top, 16U);
    struct xtensa_call0_frame *frame =
        (struct xtensa_call0_frame *)(aligned_top - sizeof(struct xtensa_call0_frame));

    /* Freestanding zero-initialization (no libc memset dependency) */
    uint32_t *words = (uint32_t *)frame;
    for (size_t i = 0; i < (sizeof(*frame) / sizeof(uint32_t)); ++i) {
        words[i] = 0U;
    }

    frame->pc = (uint32_t)(uintptr_t)entry;
    /*
     * _xt_restore_context loads PS with EXCM=1, then executes RFE which
     * atomically clears EXCM=0 -> task starts with PS.UM=1 and INTLEVEL=0.
     */
    frame->ps = XT_PS_UM | XT_PS_EXCM;
    frame->a0 = (uint32_t)(uintptr_t)uc_arch_task_exit_trap;
    frame->a1 = (uint32_t)aligned_top;
    frame->a2 = (uint32_t)(uintptr_t)arg;

    return frame;
}

UC_IRAM_TEXT void uc_arch_yield(void)
{
    uc_arch_irq_trigger_soft();
}
