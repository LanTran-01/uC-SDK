#ifndef UC_MACH_ESP8266_SOC_H
#define UC_MACH_ESP8266_SOC_H

#include <uc/sys/types.h>

/* ESP8266 Core Memory Map */
#define ESP8266_DRAM_BASE      0x3FFE8000UL
#define ESP8266_DRAM_SIZE      0x00018000UL /* 96 KB total (80 KB usable + boot stack) */
#define ESP8266_IRAM_BASE      0x40100000UL
#define ESP8266_IRAM_SIZE      0x00008000UL /* 32 KB usable with 32 KB flash cache */
#define ESP8266_IROM_BASE      0x40200000UL /* 1 MB SPI flash cached window */
#define ESP8266_ROM_BASE       0x40000000UL /* 64 KB Mask ROM */

/* Peripheral MMIO Base Addresses */
#define ESP8266_DPORT_BASE     0x3FF00000UL
#define ESP8266_UART0_BASE     0x60000000UL
#define ESP8266_SPI1_BASE      0x60000100UL /* HSPI */
#define ESP8266_SPI0_BASE      0x60000200UL /* Flash SPI */
#define ESP8266_GPIO_BASE      0x60000300UL
#define ESP8266_TIMER_BASE     0x60000600UL /* FRC1 & FRC2 */
#define ESP8266_RTC_BASE       0x60000700UL
#define ESP8266_IOMUX_BASE     0x60000800UL
#define ESP8266_WDT_BASE       0x60000900UL
#define ESP8266_UART1_BASE     0x60000F00UL

/* Default Clocks */
#define ESP8266_APB_CLK_HZ     80000000UL   /* 80 MHz peripheral/APB bus clock */
#define ESP8266_CPU_CLK_80MHZ  80000000UL
#define ESP8266_CPU_CLK_160MHZ 160000000UL

/* ESP8266 Level-1 Interrupt Lines (mapped to Xtensa LX106 INTENABLE) */
#define ESP8266_IRQ_SLC        1
#define ESP8266_IRQ_SPI        2
#define ESP8266_IRQ_GPIO       4
#define ESP8266_IRQ_UART       5  /* Shared between UART0 and UART1 */
#define ESP8266_IRQ_CCOUNT     6  /* Xtensa internal CCOMPARE0 */
#define ESP8266_IRQ_SOFT       7  /* Software interrupt (RTOS yield) */
#define ESP8266_IRQ_WDT        8
#define ESP8266_IRQ_TIMER_FRC1 9
#define ESP8266_IRQ_TIMER_FRC2 10
#define ESP8266_IRQ_NMI        14

#ifndef __ASSEMBLER__

/* 32-bit volatile MMIO register accessor */
#define ESP8266_REG(addr)      (*(volatile uint32_t *)(uintptr_t)(addr))

static inline uint32_t esp8266_reg_read(uintptr_t addr)
{
    return ESP8266_REG(addr);
}

static inline void esp8266_reg_write(uintptr_t addr, uint32_t val)
{
    ESP8266_REG(addr) = val;
}

static inline void esp8266_reg_set_bits(uintptr_t addr, uint32_t mask)
{
    ESP8266_REG(addr) |= mask;
}

static inline void esp8266_reg_clear_bits(uintptr_t addr, uint32_t mask)
{
    ESP8266_REG(addr) &= ~mask;
}

/* SoC-level clock and initialization helpers */
void esp8266_set_cpu_freq_mhz(uint32_t mhz);

#endif /* !__ASSEMBLER__ */

#endif /* UC_MACH_ESP8266_SOC_H */
