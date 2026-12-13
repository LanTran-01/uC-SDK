#ifndef UC_DRIVER_ESP8266_GPIO_H
#define UC_DRIVER_ESP8266_GPIO_H

#include <uc/driver/device.h>

/* Return the static ESP8266 GPIO controller device ("gpio0") */
struct uc_device *esp8266_gpio_device(void);

/* Initialize & register ESP8266 GPIO controller and attach GPIO IRQ handler */
int esp8266_gpio_driver_init(void);

#endif /* UC_DRIVER_ESP8266_GPIO_H */
