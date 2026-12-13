#ifndef UC_ARCH_SECTIONS_H
#define UC_ARCH_SECTIONS_H

#include <uc/sys/compiler.h>

/*
 * Memory placement attributes.
 *
 * On Xtensa/ESP8266, IRAM is scarce (32 KB) and strictly 32-bit aligned,
 * while bulk code executes from SPI flash cache (IROM). Any ISR, exception
 * handler, context-switch routine, or flash-programming code MUST be marked
 * with UC_IRAM_TEXT.
 */
#if defined(__XTENSA__)
#define UC_IRAM_TEXT    UC_SECTION(".iram.text")
#define UC_IROM_TEXT    UC_SECTION(".irom0.text")
#define UC_RODATA_FLASH UC_SECTION(".irom.rodata")
#define UC_DRAM_DATA    UC_SECTION(".dram.data")
#else
#define UC_IRAM_TEXT
#define UC_IROM_TEXT
#define UC_RODATA_FLASH
#define UC_DRAM_DATA
#endif

#endif /* UC_ARCH_SECTIONS_H */
