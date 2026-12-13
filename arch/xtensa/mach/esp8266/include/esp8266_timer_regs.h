/**
 * @file    esp8266_timer_regs.h
 * @brief   ESP8266 FRC1 & FRC2 hardware timer registers (Base: 0x60000600).
 * @details FRC1 is a 23-bit countdown timer ideal for RTOS ticks; FRC2 is a
 *          32-bit up-counter with an alarm match comparator.
 */

#ifndef UC_MACH_ESP8266_TIMER_REGS_H
#define UC_MACH_ESP8266_TIMER_REGS_H

#include "esp8266_soc.h"

/* FRC1 (23-bit countdown timer) */
#define ESP8266_FRC1_LOAD           (ESP8266_TIMER_BASE + 0x00UL)
#define ESP8266_FRC1_COUNT          (ESP8266_TIMER_BASE + 0x04UL)
#define ESP8266_FRC1_CTRL           (ESP8266_TIMER_BASE + 0x08UL)
#define ESP8266_FRC1_INT            (ESP8266_TIMER_BASE + 0x0CUL)
#define ESP8266_FRC1_LOAD_MASK      0x007FFFFFUL

/* FRC2 (32-bit up-counter with alarm comparator) */
#define ESP8266_FRC2_LOAD           (ESP8266_TIMER_BASE + 0x20UL)
#define ESP8266_FRC2_COUNT          (ESP8266_TIMER_BASE + 0x24UL)
#define ESP8266_FRC2_CTRL           (ESP8266_TIMER_BASE + 0x28UL)
#define ESP8266_FRC2_INT            (ESP8266_TIMER_BASE + 0x2CUL)
#define ESP8266_FRC2_ALARM          (ESP8266_TIMER_BASE + 0x30UL)

/* Shared FRC1/FRC2 CTRL bitfields */
#define ESP8266_FRC_CTRL_INT_LEVEL  UC_BIT(0U) /**< 0 = edge, 1 = level. */
#define ESP8266_FRC_CTRL_DIV_SHIFT  2U
#define ESP8266_FRC_CTRL_DIV_1      (0UL << ESP8266_FRC_CTRL_DIV_SHIFT)
#define ESP8266_FRC_CTRL_DIV_16     (1UL << ESP8266_FRC_CTRL_DIV_SHIFT)
#define ESP8266_FRC_CTRL_DIV_256    (2UL << ESP8266_FRC_CTRL_DIV_SHIFT)
#define ESP8266_FRC_CTRL_AUTOLOAD   UC_BIT(6U)
#define ESP8266_FRC_CTRL_ENABLE     UC_BIT(7U)
#define ESP8266_FRC_CTRL_INT_STATUS UC_BIT(8U)

#define ESP8266_FRC_INT_CLR         UC_BIT(0U)

#endif /* UC_MACH_ESP8266_TIMER_REGS_H */
