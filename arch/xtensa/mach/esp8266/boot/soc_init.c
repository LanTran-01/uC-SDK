#include <uc/arch/barrier.h>
#include <uc/arch/cpu.h>
#include <uc/arch/sections.h>
#include <uc/sys/compiler.h>
#include <uc/sys/types.h>

#include "esp8266_dport_regs.h"
#include "esp8266_rom.h"
#include "esp8266_soc.h"
#include "esp8266_wdt_regs.h"

/* Weak hooks implemented by boards/, rtos/, and app/ layers */
UC_WEAK void board_early_init(void)
{
}

UC_WEAK void uc_rtos_init(void)
{
}

UC_WEAK void uc_app_main(void)
{
}

/*
 * IRAM-resident early SoC bring-up invoked from crt0.S before flash cache
 * is enabled. Must NOT call any code located in IROM (0x40210000).
 */
UC_IRAM_TEXT void esp8266_soc_early_init(void)
{
    /* Disable hardware watchdog during early bare-metal bring-up */
    ets_wdt_disable();
    esp8266_reg_clear_bits(ESP8266_WDT_CTL, ESP8266_WDT_CTL_ENABLE);
    uc_arch_mem_barrier();

    /*
     * Enable 32 KB SPI flash instruction cache mapping flash 0x000000..0x0FFFFF
     * into 0x40200000..0x402FFFFF (so 0x10000.bin executes at 0x40210000).
     */
    Cache_Read_Enable(0U, 0U, 1U);

    /* Initialize Xtensa LX106 core (install IRAM VECBASE, PS.UM=1, arm soft IRQ) */
    uc_arch_cpu_init();
}

UC_IRAM_TEXT void esp8266_set_cpu_freq_mhz(uint32_t mhz)
{
    if (mhz >= 160U) {
        esp8266_reg_set_bits(ESP8266_DPORT_CPU_CLOCK, ESP8266_DPORT_CPU_CLK_160MHZ);
    } else {
        esp8266_reg_clear_bits(ESP8266_DPORT_CPU_CLOCK, ESP8266_DPORT_CPU_CLK_160MHZ);
    }
    uc_arch_mem_barrier();
}

/*
 * High-level boot continuation executed from flash-cached IROM.
 */
UC_IROM_TEXT UC_NORETURN void esp8266_boot_main(void)
{
    board_early_init();
    uc_rtos_init();
    uc_app_main();
    uc_arch_halt();
}
