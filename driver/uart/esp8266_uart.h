#ifndef UC_DRIVER_ESP8266_UART_H
#define UC_DRIVER_ESP8266_UART_H

#include <uc/driver/device.h>
#include <uc/sys/types.h>

/* Return the static ESP8266 UART device (0 = "uart0", 1 = "uart1") */
struct uc_device *esp8266_uart_device(uint32_t uart_id);

/* Register ESP8266 UART0 and UART1 devices with driver/core */
int esp8266_uart_driver_init(void);

#endif /* UC_DRIVER_ESP8266_UART_H */
