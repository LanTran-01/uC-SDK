/**
 * @file    board.h
 * @brief   Pinout and hardware defaults for Wemos / LOLIN D1 Mini (ESP-12F, 4 MB).
 * @details Maps silk-screen board pins (`D0..D8`), onboard active-low LED,
 *          and UART0 console settings to ESP8266 GPIO numbers.
 */

#ifndef UC_BOARD_ESP8266_WEMOS_D1_MINI_H
#define UC_BOARD_ESP8266_WEMOS_D1_MINI_H

#include <uc/board.h>

#define BOARD_NAME              "wemos_d1_mini"
#define BOARD_SOC               "esp8266"
#define BOARD_XTAL_FREQ_MHZ     26U
#define BOARD_FLASH_SIZE_MB     4U

/* Console UART defaults */
#define BOARD_CONSOLE_UART_ID   0U
#define BOARD_CONSOLE_BAUD      115200U

/* Onboard LED */
#define BOARD_LED_PIN           2U   /**< ESP-12F module blue LED (D4, active-low). */
#define BOARD_LED_ACTIVE_LOW    1U

/* Wemos D1 Mini Silk-Screen Pin Aliases -> ESP8266 GPIO Numbers */
#define WEMOS_D0                16U
#define WEMOS_D1                5U   /**< Typical I2C SCL. */
#define WEMOS_D2                4U   /**< Typical I2C SDA. */
#define WEMOS_D3                0U
#define WEMOS_D4                2U
#define WEMOS_D5                14U  /**< HSPI SCLK. */
#define WEMOS_D6                12U  /**< HSPI MISO. */
#define WEMOS_D7                13U  /**< HSPI MOSI. */
#define WEMOS_D8                15U  /**< HSPI CS.   */

#endif /* UC_BOARD_ESP8266_WEMOS_D1_MINI_H */
