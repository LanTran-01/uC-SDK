/**
 * @file    cpu.c
 * @brief   Xtensa LX106 CPU core initialization, cycle counter, and task frames.
 * @details Implements `include/uc/arch/cpu.h` and the C portion of
 *          `include/uc/arch/context.h` for the Xtensa LX106 Call0 ABI core.
 */

#include <uc/arch/context.h>
#include <uc/arch/cpu.h>
#include <uc/arch/irq.h>
#include <uc/arch/sections.h>
#include <uc/sys/compiler.h>
#include <uc/sys/types.h>

#include "xtensa_asm.h"
#include "xtensa_frame.h"
#include "xtensa_specreg.h"

/** @brief IRAM vector table base exported by `vectors.S` (256-byte aligned). */
extern char xt_vecbase[];

UC_IRAM_TEXT void uc_arch_set_vecbase(uintptr_t addr)
{
    xtensa_set_vecbase((uint32_t)addr);
    xtensa_isync();
}

UC_IRAM_TEXT void uc_arch_cpu_init(void)
{
    /* Mask all CPU interrupt lines and clear any latched edge/software IRQs */
    xtensa_set_intenable(0U);
    xtensa_set_intclear(XT_LX106_IRQ_CLEARABLE_MASK);
    xtensa_esync();

    /* Relocate VECBASE from Mask ROM (0x40000000) to IRAM (0x40100000) */
    uc_arch_set_vecbase((uintptr_t)xt_vecbase);

    /*
     * Enable User Vector Mode (PS.UM = 1) so Level-1 interrupts route through
     * UserExceptionVector (+0x50), while keeping interrupts masked (level 15)
     * until board/RTOS init explicitly enables them.
     */
    xtensa_set_ps((uint32_t)XT_PS_UM | (uint32_t)XT_PS_INTLEVEL(15U));
    xtensa_rsync();

    /* Pre-arm software interrupt line 7 so uc_arch_yield() works immediately */
    xtensa_set_intenable(1UL << XT_LX106_IRQ_SOFT);
    xtensa_esync();
}

UC_IRAM_TEXT uint32_t uc_arch_cycle_count(void)
{
    return xtensa_get_ccount();
}

UC_IRAM_TEXT void uc_arch_cycle_compare_set(uint32_t value)
{
    xtensa_set_ccompare0(value);
    xtensa_esync();
}

UC_NORETURN UC_IRAM_TEXT void uc_arch_halt(void)
{
    (void)xtensa_rsil_15();
    for (;;) {
        xtensa_waiti_15();
    }
}

UC_WEAK UC_NORETURN UC_IRAM_TEXT void uc_arch_task_exit_trap(void)
{
    uc_arch_halt();
}

void *uc_arch_stack_init(void *stack_top, uc_task_entry_t entry, void *arg)
{
    uintptr_t aligned_top = UC_ALIGN_DOWN((uintptr_t)stack_top, 16U);
    uintptr_t frame_addr  = aligned_top - sizeof(struct xtensa_call0_frame);
    struct xtensa_call0_frame *frame = (struct xtensa_call0_frame *)frame_addr;

    /* Freestanding zero-initialization (no dependency on libc memset) */
    uint32_t *words = (uint32_t *)frame;
    size_t word_count = sizeof(*frame) / sizeof(uint32_t);
    for (size_t i = 0U; i < word_count; ++i) {
        words[i] = 0U;
    }

    /*
     * xt_restore_context loads PS with EXCM=1, then executes RFE which
     * atomically clears EXCM=0 -> task starts with PS.UM=1 and INTLEVEL=0.
     */
    frame->pc = (uint32_t)(uintptr_t)entry;
    frame->ps = (uint32_t)XT_PS_UM | (uint32_t)XT_PS_EXCM;
    frame->a0 = (uint32_t)(uintptr_t)uc_arch_task_exit_trap;
    frame->a1 = (uint32_t)aligned_top;
    frame->a2 = (uint32_t)(uintptr_t)arg;

    return (void *)frame;
}

UC_IRAM_TEXT void uc_arch_yield(void)
{
    uc_arch_irq_trigger_soft();
}
