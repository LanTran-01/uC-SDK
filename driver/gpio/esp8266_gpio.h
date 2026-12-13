/**
 * @file    esp8266_gpio.h
 * @brief   ESP8266 GPIO controller registration interface.
 * @details Included by ESP8266 board files (`boards/esp8266/<board>/board.c`)
 *          to initialize and expose the `"gpio0"` device handle.
 */

#ifndef UC_DRIVER_ESP8266_GPIO_H
#define UC_DRIVER_ESP8266_GPIO_H

#include <uc/driver/device.h>
#include <uc/sys/types.h>

/**
 * @brief   Retrieve the static ESP8266 GPIO controller device (`"gpio0"`).
 * @return  Pointer to the ESP8266 `struct uc_device`.
 */
struct uc_device *esp8266_gpio_device(void);

/**
 * @brief   Initialize and register the ESP8266 GPIO controller and its IRQ.
 * @return  `UC_OK` on success, or negative `uc_err_t` code on failure.
 */
uc_err_t esp8266_gpio_driver_init(void);

#endif /* UC_DRIVER_ESP8266_GPIO_H */
