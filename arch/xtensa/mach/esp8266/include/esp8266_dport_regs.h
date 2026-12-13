/**
 * @file    esp8266_dport_regs.h
 * @brief   ESP8266 DPORT system control registers (Base: 0x3FF00000).
 * @details Controls edge-triggered peripheral IRQ routing, 80/160 MHz CPU
 *          clock switching, SPI flash cache settings, and UART pin swapping.
 */

#ifndef UC_MACH_ESP8266_DPORT_REGS_H
#define UC_MACH_ESP8266_DPORT_REGS_H

#include "esp8266_soc.h"

#define ESP8266_DPORT_EDGE_INT_ENABLE  (ESP8266_DPORT_BASE + 0x04UL) /**< Edge IRQ routing mask. */
#define ESP8266_DPORT_SPI_CACHE_CTRL   (ESP8266_DPORT_BASE + 0x0CUL) /**< SPI flash cache control. */
#define ESP8266_DPORT_CPU_CLOCK        (ESP8266_DPORT_BASE + 0x14UL) /**< CPU clock selector. */
#define ESP8266_DPORT_IOSWAP           (ESP8266_DPORT_BASE + 0x28UL) /**< Peripheral pin swap. */

/* DPORT_EDGE_INT_ENABLE bitfields */
#define ESP8266_DPORT_EDGE_INT_WDT     UC_BIT(0U) /**< Route WDT IRQ to CPU. */
#define ESP8266_DPORT_EDGE_INT_TIMER1  UC_BIT(1U) /**< Route FRC1 IRQ to CPU. */
#define ESP8266_DPORT_EDGE_INT_TIMER2  UC_BIT(2U) /**< Route FRC2 IRQ to CPU. */

/* DPORT_CPU_CLOCK bitfields */
#define ESP8266_DPORT_CPU_CLK_160MHZ   UC_BIT(0U) /**< 0 = 80 MHz, 1 = 160 MHz. */

/* DPORT_IOSWAP bitfields */
#define ESP8266_DPORT_IOSWAP_UART0     UC_BIT(2U) /**< Swap UART0 TX/RX to GPIO15/13. */

#endif /* UC_MACH_ESP8266_DPORT_REGS_H */
