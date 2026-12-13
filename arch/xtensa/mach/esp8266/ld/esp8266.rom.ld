/*
 * @file    esp8266.rom.ld
 * @brief   Verified ESP8266EX Mask ROM symbol addresses (0x40000000-0x4000FFFF).
 * @details Passed to the linker alongside `esp8266.flash.4m.ld` via `-T`.
 *          Using `PROVIDE` allows any ROM function to be cleanly overridden
 *          by a pure C implementation in RAM/flash without linker conflicts.
 */

PROVIDE ( ets_install_putc1  = 0x4000242c );
PROVIDE ( ets_printf         = 0x400024cc );
PROVIDE ( software_reset     = 0x4000264c );
PROVIDE ( ets_delay_us       = 0x40002ecc );
PROVIDE ( ets_wdt_enable     = 0x40002fa0 );
PROVIDE ( ets_wdt_disable    = 0x400030f0 );
PROVIDE ( uart_div_modify    = 0x400039d8 );
PROVIDE ( Cache_Read_Enable  = 0x40004678 );
PROVIDE ( Cache_Read_Disable = 0x400047f0 );
PROVIDE ( SPIEraseSector     = 0x40004a00 );
PROVIDE ( SPIWrite           = 0x40004a4c );
PROVIDE ( SPIRead            = 0x40004b1c );
