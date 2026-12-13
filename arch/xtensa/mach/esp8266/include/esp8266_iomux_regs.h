#ifndef UC_MACH_ESP8266_IOMUX_REGS_H
#define UC_MACH_ESP8266_IOMUX_REGS_H

#include "esp8266_soc.h"

/* IOMUX Pin Configuration Registers (Base: 0x60000800) */
#define ESP8266_IOMUX_CONF          (ESP8266_IOMUX_BASE + 0x00UL)
#define ESP8266_IOMUX_MTDI          (ESP8266_IOMUX_BASE + 0x04UL) /* GPIO12 */
#define ESP8266_IOMUX_MTCK          (ESP8266_IOMUX_BASE + 0x08UL) /* GPIO13 */
#define ESP8266_IOMUX_MTMS          (ESP8266_IOMUX_BASE + 0x0CUL) /* GPIO14 */
#define ESP8266_IOMUX_MTDO          (ESP8266_IOMUX_BASE + 0x10UL) /* GPIO15 */
#define ESP8266_IOMUX_U0RXD         (ESP8266_IOMUX_BASE + 0x14UL) /* GPIO3  */
#define ESP8266_IOMUX_U0TXD         (ESP8266_IOMUX_BASE + 0x18UL) /* GPIO1  */
#define ESP8266_IOMUX_SD_CLK        (ESP8266_IOMUX_BASE + 0x1CUL) /* GPIO6  */
#define ESP8266_IOMUX_SD_DATA0      (ESP8266_IOMUX_BASE + 0x20UL) /* GPIO7  */
#define ESP8266_IOMUX_SD_DATA1      (ESP8266_IOMUX_BASE + 0x24UL) /* GPIO8  */
#define ESP8266_IOMUX_SD_DATA2      (ESP8266_IOMUX_BASE + 0x28UL) /* GPIO9  */
#define ESP8266_IOMUX_SD_DATA3      (ESP8266_IOMUX_BASE + 0x2CUL) /* GPIO10 */
#define ESP8266_IOMUX_SD_CMD        (ESP8266_IOMUX_BASE + 0x30UL) /* GPIO11 */
#define ESP8266_IOMUX_GPIO0         (ESP8266_IOMUX_BASE + 0x34UL) /* GPIO0  */
#define ESP8266_IOMUX_GPIO2         (ESP8266_IOMUX_BASE + 0x38UL) /* GPIO2  */
#define ESP8266_IOMUX_GPIO4         (ESP8266_IOMUX_BASE + 0x3CUL) /* GPIO4  */
#define ESP8266_IOMUX_GPIO5         (ESP8266_IOMUX_BASE + 0x40UL) /* GPIO5  */

/* IOMUX Pin Bitfields */
#define ESP8266_IOMUX_SLEEP_OE      UC_BIT(0)
#define ESP8266_IOMUX_SLEEP_SEL     UC_BIT(1)
#define ESP8266_IOMUX_SLEEP_PULLDN  UC_BIT(2)
#define ESP8266_IOMUX_SLEEP_PULLUP  UC_BIT(3)
#define ESP8266_IOMUX_PULLDOWN      UC_BIT(6)
#define ESP8266_IOMUX_PULLUP        UC_BIT(7)

/*
 * ESP8266 IOMUX function select bits are split non-contiguously:
 *   func[1:0] -> bits [5:4]
 *   func[2]   -> bit  [8]
 */
#define ESP8266_IOMUX_FUNC_MASK     ((0x3UL << 4) | (0x1UL << 8))
#define ESP8266_IOMUX_FUNC(f) \
    ((((uint32_t)(f) & 0x3UL) << 4) | ((((uint32_t)(f) >> 2) & 0x1UL) << 8))

/* Common Pin Functions */
#define ESP8266_FUNC_GPIO0          0U
#define ESP8266_FUNC_U0TXD          0U
#define ESP8266_FUNC_GPIO1          3U
#define ESP8266_FUNC_GPIO2          0U
#define ESP8266_FUNC_U1TXD          2U
#define ESP8266_FUNC_U0RXD          0U
#define ESP8266_FUNC_GPIO3          3U
#define ESP8266_FUNC_GPIO4          0U
#define ESP8266_FUNC_GPIO5          0U
#define ESP8266_FUNC_GPIO12         3U
#define ESP8266_FUNC_GPIO13         3U
#define ESP8266_FUNC_GPIO14         3U
#define ESP8266_FUNC_GPIO15         3U

#endif /* UC_MACH_ESP8266_IOMUX_REGS_H */
