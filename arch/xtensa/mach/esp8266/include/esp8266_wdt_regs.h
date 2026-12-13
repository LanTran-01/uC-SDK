/**
 * @file    esp8266_wdt_regs.h
 * @brief   ESP8266 hardware watchdog timer registers (Base: 0x60000900).
 */

#ifndef UC_MACH_ESP8266_WDT_REGS_H
#define UC_MACH_ESP8266_WDT_REGS_H

#include "esp8266_soc.h"

#define ESP8266_WDT_CTL             (ESP8266_WDT_BASE + 0x00UL) /**< Control register. */
#define ESP8266_WDT_OP              (ESP8266_WDT_BASE + 0x04UL) /**< Stage 0 timeout. */
#define ESP8266_WDT_OP_ND           (ESP8266_WDT_BASE + 0x08UL) /**< Stage 1 timeout. */
#define ESP8266_WDT_RST             (ESP8266_WDT_BASE + 0x14UL) /**< Watchdog feed register. */

#define ESP8266_WDT_CTL_ENABLE      UC_BIT(0U) /**< 1 = WDT enabled, 0 = disabled. */
#define ESP8266_WDT_FEED_KEY        0x73UL     /**< Magic value to feed hardware WDT. */

#endif /* UC_MACH_ESP8266_WDT_REGS_H */
