#ifndef UC_MACH_ESP8266_WDT_REGS_H
#define UC_MACH_ESP8266_WDT_REGS_H

#include "esp8266_soc.h"

/* Hardware Watchdog Timer Registers (Base: 0x60000900) */
#define ESP8266_WDT_CTL             (ESP8266_WDT_BASE + 0x00UL)
#define ESP8266_WDT_OP              (ESP8266_WDT_BASE + 0x04UL)
#define ESP8266_WDT_OP_ND           (ESP8266_WDT_BASE + 0x08UL)
#define ESP8266_WDT_RST             (ESP8266_WDT_BASE + 0x14UL)

#define ESP8266_WDT_CTL_ENABLE      UC_BIT(0)
#define ESP8266_WDT_FEED_KEY        0x73UL

#endif /* UC_MACH_ESP8266_WDT_REGS_H */
