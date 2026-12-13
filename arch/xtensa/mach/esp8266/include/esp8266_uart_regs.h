/**
 * @file    esp8266_uart_regs.h
 * @brief   ESP8266 UART0 (0x60000000) & UART1 (0x60000F00) register map.
 * @details Covers hardware TX/RX FIFOs (128 bytes each), clock divider,
 *          line framing (`CONF0`), FIFO status counts, and interrupt masks.
 */

#ifndef UC_MACH_ESP8266_UART_REGS_H
#define UC_MACH_ESP8266_UART_REGS_H

#include "esp8266_soc.h"

/** @brief Resolve MMIO base address for UART instance `n` (0 or 1). */
#define ESP8266_UART_BASE(n)        (((n) == 0U) ? ESP8266_UART0_BASE : ESP8266_UART1_BASE)

/* UART Register Offsets */
#define ESP8266_UART_FIFO(n)        (ESP8266_UART_BASE(n) + 0x00UL)
#define ESP8266_UART_INT_RAW(n)     (ESP8266_UART_BASE(n) + 0x04UL)
#define ESP8266_UART_INT_ST(n)      (ESP8266_UART_BASE(n) + 0x08UL)
#define ESP8266_UART_INT_ENA(n)     (ESP8266_UART_BASE(n) + 0x0CUL)
#define ESP8266_UART_INT_CLR(n)     (ESP8266_UART_BASE(n) + 0x10UL)
#define ESP8266_UART_CLKDIV(n)      (ESP8266_UART_BASE(n) + 0x14UL)
#define ESP8266_UART_AUTOBAUD(n)    (ESP8266_UART_BASE(n) + 0x18UL)
#define ESP8266_UART_STATUS(n)      (ESP8266_UART_BASE(n) + 0x1CUL)
#define ESP8266_UART_CONF0(n)       (ESP8266_UART_BASE(n) + 0x20UL)
#define ESP8266_UART_CONF1(n)       (ESP8266_UART_BASE(n) + 0x24UL)

/* UART_INT_* bits */
#define ESP8266_UART_INT_RXFIFO_FULL  UC_BIT(0U)
#define ESP8266_UART_INT_TXFIFO_EMPTY UC_BIT(1U)
#define ESP8266_UART_INT_PARITY_ERR   UC_BIT(2U)
#define ESP8266_UART_INT_FRM_ERR      UC_BIT(3U)
#define ESP8266_UART_INT_RXFIFO_OVF   UC_BIT(4U)
#define ESP8266_UART_INT_RXFIFO_TOUT  UC_BIT(8U)

/* UART_STATUS bitfields */
#define ESP8266_UART_RXFIFO_CNT_MASK  0x000000FFUL
#define ESP8266_UART_TXFIFO_CNT_SHIFT 16U
#define ESP8266_UART_TXFIFO_CNT_MASK  (0x000000FFUL << ESP8266_UART_TXFIFO_CNT_SHIFT)
#define ESP8266_UART_FIFO_LEN         128U

/* UART_CONF0 bitfields */
#define ESP8266_UART_CONF0_PARITY     UC_BIT(0U)
#define ESP8266_UART_CONF0_PARITY_EN  UC_BIT(1U)
#define ESP8266_UART_CONF0_BITS_SHIFT 2U  /**< 0=5b, 1=6b, 2=7b, 3=8b. */
#define ESP8266_UART_CONF0_STOP_SHIFT 4U  /**< 1=1b, 2=1.5b, 3=2b. */
#define ESP8266_UART_CONF0_RXFIFO_RST UC_BIT(17U)
#define ESP8266_UART_CONF0_TXFIFO_RST UC_BIT(18U)

#define ESP8266_UART_CONF0_8N1        ((3UL << ESP8266_UART_CONF0_BITS_SHIFT) | \
                                       (1UL << ESP8266_UART_CONF0_STOP_SHIFT))

#endif /* UC_MACH_ESP8266_UART_REGS_H */
