/**
 * @file    esp8266_uart.h
 * @brief   ESP8266 UART0 & UART1 controller registration interface.
 * @details Included by ESP8266 board files (`boards/esp8266/<board>/board.c`)
 *          to register and retrieve `"uart0"` and `"uart1"` handles.
 */

#ifndef UC_DRIVER_ESP8266_UART_H
#define UC_DRIVER_ESP8266_UART_H

#include <uc/driver/device.h>
#include <uc/sys/types.h>

/**
 * @brief   Retrieve the static ESP8266 UART device descriptor.
 * @param   uart_id  `0` for UART0 (full-duplex) or `1` for UART1 (TX-only).
 * @return  Pointer to matching `struct uc_device`, or `NULL` if invalid.
 */
struct uc_device *esp8266_uart_device(uint32_t uart_id);

/**
 * @brief   Register `"uart0"` and `"uart1"` with the global device registry.
 * @return  `UC_OK` on success, or negative `uc_err_t` code on failure.
 */
uc_err_t esp8266_uart_driver_init(void);

#endif /* UC_DRIVER_ESP8266_UART_H */
