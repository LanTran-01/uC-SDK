/**
 * @file    esp8266_soc.h
 * @brief   ESP8266EX memory map, peripheral base addresses, IRQs, and MMIO helpers.
 * @details Single source of truth for silicon-level addresses shared by ESP8266
 *          startup (`boot/`) and peripheral drivers (`driver/`).
 */

#ifndef UC_MACH_ESP8266_SOC_H
#define UC_MACH_ESP8266_SOC_H

#include <uc/sys/compiler.h>
#include <uc/sys/types.h>

/* --------------------------------------------------------------------------
 * ESP8266EX Core Memory Regions
 * -------------------------------------------------------------------------- */
#define ESP8266_DRAM_BASE      0x3FFE8000UL /**< Data RAM base (96 KB total). */
#define ESP8266_DRAM_SIZE      0x00018000UL /**< Total DRAM span (80 KB + stack). */
#define ESP8266_IRAM_BASE      0x40100000UL /**< Instruction RAM base (32 KB). */
#define ESP8266_IRAM_SIZE      0x00008000UL /**< Usable IRAM with 32 KB flash cache. */
#define ESP8266_IROM_BASE      0x40200000UL /**< 1 MB SPI flash cached window. */
#define ESP8266_ROM_BASE       0x40000000UL /**< 64 KB immutable Mask ROM. */

/* --------------------------------------------------------------------------
 * Peripheral MMIO Base Addresses
 * -------------------------------------------------------------------------- */
#define ESP8266_DPORT_BASE     0x3FF00000UL /**< DPORT system & clock control. */
#define ESP8266_UART0_BASE     0x60000000UL /**< UART0 full-duplex controller. */
#define ESP8266_SPI1_BASE      0x60000100UL /**< HSPI (user SPI master/slave). */
#define ESP8266_SPI0_BASE      0x60000200UL /**< Boot flash SPI0 controller. */
#define ESP8266_GPIO_BASE      0x60000300UL /**< GPIO0..15 controller. */
#define ESP8266_TIMER_BASE     0x60000600UL /**< Hardware FRC1 & FRC2 timers. */
#define ESP8266_RTC_BASE       0x60000700UL /**< RTC domain & GPIO16 registers. */
#define ESP8266_IOMUX_BASE     0x60000800UL /**< Pin multiplexer & pull-up pads. */
#define ESP8266_WDT_BASE       0x60000900UL /**< Hardware watchdog timer. */
#define ESP8266_UART1_BASE     0x60000F00UL /**< UART1 TX-only debug controller. */

/* --------------------------------------------------------------------------
 * Clock Frequencies
 * -------------------------------------------------------------------------- */
#define ESP8266_APB_CLK_HZ     80000000UL   /**< Peripheral APB bus clock (80 MHz). */
#define ESP8266_CPU_CLK_80MHZ  80000000UL   /**< Standard CPU frequency (80 MHz). */
#define ESP8266_CPU_CLK_160MHZ 160000000UL  /**< Turbo CPU frequency (160 MHz). */

/* --------------------------------------------------------------------------
 * ESP8266 Level-1 Interrupt Numbers (Xtensa LX106 INTENABLE bit positions)
 * -------------------------------------------------------------------------- */
#define ESP8266_IRQ_SLC        1U  /**< SDIO / DMA SLC interrupt. */
#define ESP8266_IRQ_SPI        2U  /**< SPI / HSPI interrupt. */
#define ESP8266_IRQ_GPIO       4U  /**< GPIO0..15 edge/level interrupt. */
#define ESP8266_IRQ_UART       5U  /**< Shared UART0 / UART1 interrupt. */
#define ESP8266_IRQ_CCOUNT     6U  /**< Xtensa internal CCOMPARE0 timer. */
#define ESP8266_IRQ_SOFT       7U  /**< Software interrupt (RTOS yield). */
#define ESP8266_IRQ_WDT        8U  /**< Watchdog timer interrupt. */
#define ESP8266_IRQ_TIMER_FRC1 9U  /**< FRC1 hardware timer interrupt. */
#define ESP8266_IRQ_TIMER_FRC2 10U /**< FRC2 hardware timer interrupt. */
#define ESP8266_IRQ_NMI        14U /**< Level-3 non-maskable interrupt. */

#ifndef __ASSEMBLER__

/**
 * @brief   Volatile 32-bit MMIO register dereference.
 * @note    MISRA C:2012 Rule 11.4 deviation: Converting fixed hardware
 *          register addresses to `volatile uint32_t *` is required for
 *          bare-metal MMIO access and is isolated inside these helpers.
 */
#define ESP8266_REG(addr)      (*(volatile uint32_t *)(uintptr_t)(addr))

/**
 * @brief   Read a 32-bit memory-mapped ESP8266 hardware register.
 * @param   addr  Absolute 32-bit aligned MMIO address.
 * @return  32-bit value read from hardware.
 */
static inline uint32_t esp8266_reg_read(uintptr_t addr)
{
    return ESP8266_REG(addr);
}

/**
 * @brief   Write a 32-bit value to a memory-mapped ESP8266 hardware register.
 * @param   addr  Absolute 32-bit aligned MMIO address.
 * @param   val   32-bit value to write.
 */
static inline void esp8266_reg_write(uintptr_t addr, uint32_t val)
{
    ESP8266_REG(addr) = val;
}

/**
 * @brief   Set bits specified by `mask` in a 32-bit MMIO register (read-modify-write).
 * @param   addr  Absolute 32-bit aligned MMIO address.
 * @param   mask  Bitmask of bits to set to 1.
 */
static inline void esp8266_reg_set_bits(uintptr_t addr, uint32_t mask)
{
    ESP8266_REG(addr) |= mask;
}

/**
 * @brief   Clear bits specified by `mask` in a 32-bit MMIO register (read-modify-write).
 * @param   addr  Absolute 32-bit aligned MMIO address.
 * @param   mask  Bitmask of bits to clear to 0.
 */
static inline void esp8266_reg_clear_bits(uintptr_t addr, uint32_t mask)
{
    ESP8266_REG(addr) &= ~mask;
}

/**
 * @brief   IRAM-resident early SoC bring-up called from `crt0.S`.
 * @details Disables WDT, enables 32 KB SPI flash instruction cache, and
 *          initializes the Xtensa LX106 core vectors.
 */
void esp8266_soc_early_init(void);

/**
 * @brief   IROM-resident boot continuation called from `crt0.S`.
 * @details Invokes `board_early_init()`, `uc_rtos_init()`, and `uc_app_main()`.
 */
UC_NORETURN void esp8266_boot_main(void);

/**
 * @brief   Switch ESP8266 CPU clock between 80 MHz and 160 MHz.
 * @param   mhz   Desired CPU frequency (`160` enables turbo; anything else selects 80 MHz).
 */
void esp8266_set_cpu_freq_mhz(uint32_t mhz);

#endif /* !__ASSEMBLER__ */

#endif /* UC_MACH_ESP8266_SOC_H */
