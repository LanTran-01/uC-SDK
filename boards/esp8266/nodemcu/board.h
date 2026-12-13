/**
 * @file    board.h
 * @brief   Pinout and hardware defaults for NodeMCU v2/v3 (ESP-12E/F, 4 MB).
 * @details Maps silk-screen board pins (`D0..D8`), onboard active-low LEDs,
 *          FLASH button, and UART0 console settings to ESP8266 GPIO numbers.
 */

#ifndef UC_BOARD_ESP8266_NODEMCU_H
#define UC_BOARD_ESP8266_NODEMCU_H

#include <uc/board.h>

#define BOARD_NAME              "nodemcu"
#define BOARD_SOC               "esp8266"
#define BOARD_XTAL_FREQ_MHZ     26U
#define BOARD_FLASH_SIZE_MB     4U

/* Console UART defaults */
#define BOARD_CONSOLE_UART_ID   0U
#define BOARD_CONSOLE_BAUD      115200U

/* Onboard LEDs & Buttons */
#define BOARD_LED_PIN           2U   /**< ESP-12E module blue LED (D4, active-low). */
#define BOARD_LED_ACTIVE_LOW    1U
#define BOARD_LED2_PIN          16U  /**< NodeMCU PCB LED near USB (D0, active-low). */
#define BOARD_BTN_FLASH_PIN     0U   /**< FLASH button (D3, active-low). */

/* NodeMCU Silk-Screen Pin Aliases -> ESP8266 GPIO Numbers */
#define NODEMCU_D0              16U
#define NODEMCU_D1              5U   /**< Typical I2C SCL. */
#define NODEMCU_D2              4U   /**< Typical I2C SDA. */
#define NODEMCU_D3              0U
#define NODEMCU_D4              2U
#define NODEMCU_D5              14U  /**< HSPI SCLK. */
#define NODEMCU_D6              12U  /**< HSPI MISO. */
#define NODEMCU_D7              13U  /**< HSPI MOSI. */
#define NODEMCU_D8              15U  /**< HSPI CS.   */

#endif /* UC_BOARD_ESP8266_NODEMCU_H */
