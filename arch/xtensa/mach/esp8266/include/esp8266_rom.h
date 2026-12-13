/**
 * @file    esp8266_rom.h
 * @brief   C prototypes for verified ESP8266 Mask ROM utility functions.
 * @details Fixed ROM addresses are supplied at link time by
 *          `arch/xtensa/mach/esp8266/ld/esp8266.rom.ld`.
 */

#ifndef UC_MACH_ESP8266_ROM_H
#define UC_MACH_ESP8266_ROM_H

#include <uc/sys/compiler.h>
#include <uc/sys/types.h>

/**
 * @brief   Enable the SPI flash instruction cache (maps flash into 0x40200000).
 * @param   odd_even  Flash half-bank selector (0 for standard v1 boot).
 * @param   mb_count  1 MB flash window index (0 for first 1 MB).
 * @param   size_flag 0 = 16 KB cache, 1 = 32 KB cache.
 */
void Cache_Read_Enable(uint32_t odd_even, uint32_t mb_count, uint32_t size_flag);

/** @brief Disable SPI flash instruction cache (must be called from IRAM). */
void Cache_Read_Disable(void);

/**
 * @brief   Erase one 4 KB SPI flash sector (IRAM-only, cache disabled).
 * @param   sector  4 KB sector index.
 * @return  0 on success, non-zero on error.
 */
int32_t SPIEraseSector(uint32_t sector);

/**
 * @brief   Program bytes into external SPI flash (IRAM-only, cache disabled).
 * @param   addr  4-byte aligned byte offset in flash.
 * @param   src   4-byte aligned source RAM buffer.
 * @param   size  Byte length (multiple of 4).
 * @return  0 on success, non-zero on error.
 */
int32_t SPIWrite(uint32_t addr, const void *src, uint32_t size);

/**
 * @brief   Read bytes from external SPI flash (IRAM-only, cache disabled).
 * @param   addr  4-byte aligned byte offset in flash.
 * @param   dst   4-byte aligned destination RAM buffer.
 * @param   size  Byte length (multiple of 4).
 * @return  0 on success, non-zero on error.
 */
int32_t SPIRead(uint32_t addr, void *dst, uint32_t size);

/** @brief Enable hardware watchdog timer via Mask ROM helper. */
void ets_wdt_enable(void);

/** @brief Disable hardware watchdog timer via Mask ROM helper. */
void ets_wdt_disable(void);

/**
 * @brief   Busy-wait delay in microseconds provided by Mask ROM.
 * @param   us  Duration in microseconds.
 */
void ets_delay_us(uint32_t us);

/**
 * @brief   Program UART clock divisor via Mask ROM helper.
 * @param   uart_no        UART index (0 or 1).
 * @param   div_latch_val  Divider value (`APB_CLK / baudrate`).
 */
void uart_div_modify(uint32_t uart_no, uint32_t div_latch_val);

/**
 * @brief   Register character output callback used by ROM `ets_printf()`.
 * @param   putc_fn  Function printing a single character.
 */
void ets_install_putc1(void (*putc_fn)(char c));

/**
 * @brief   Formatted debug print in Mask ROM.
 * @note    MISRA C:2012 Rule 17.1 deviation: ROM-fixed variadic debug API;
 *          do not use in safety-critical production paths.
 */
int32_t ets_printf(const char *fmt, ...);

/** @brief Trigger an immediate software reset via Mask ROM. */
UC_NORETURN void software_reset(void);

#endif /* UC_MACH_ESP8266_ROM_H */
