#ifndef UC_MACH_ESP8266_ROM_H
#define UC_MACH_ESP8266_ROM_H

#include <uc/sys/compiler.h>
#include <uc/sys/types.h>

/*
 * Verified ESP8266 Mask ROM Entry Points.
 * Concrete addresses are provided by arch/xtensa/mach/esp8266/ld/esp8266.rom.ld.
 */

/* SPI Flash Instruction Cache (0x40200000..0x402FFFFF) */
void Cache_Read_Enable(uint32_t odd_even, uint32_t mb_count, uint32_t no_idea);
void Cache_Read_Disable(void);

/* SPI Flash Raw Operations (must be called from IRAM with cache disabled) */
int SPIEraseSector(uint32_t sector);
int SPIWrite(uint32_t addr, const void *src, uint32_t size);
int SPIRead(uint32_t addr, void *dst, uint32_t size);

/* ROM Watchdog, Delay, Reset & Early Console Helpers */
void ets_wdt_enable(void);
void ets_wdt_disable(void);
void ets_delay_us(uint32_t us);
void uart_div_modify(uint32_t uart_no, uint32_t div_latch_val);
void ets_install_putc1(void (*putc_fn)(char c));
int  ets_printf(const char *fmt, ...);
UC_NORETURN void software_reset(void);

#endif /* UC_MACH_ESP8266_ROM_H */
