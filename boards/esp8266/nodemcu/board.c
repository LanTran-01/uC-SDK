/**
 * @file    board.c
 * @brief   NodeMCU v2/v3 board bring-up implementation.
 * @details Overrides weak `board_early_init()` to initialize ESP8266 GPIO,
 *          bring up the UART0 serial console at 115200 8N1, and configure
 *          both onboard active-low LEDs (GPIO2 and GPIO16) to start OFF.
 */

#include "board.h"

#include <uc/driver/gpio.h>
#include <uc/driver/uart.h>

#include "esp8266_gpio.h"
#include "esp8266_uart.h"

static struct uc_device *s_console_uart = NULL;
static struct uc_device *s_gpio = NULL;

void board_early_init(void)
{
    (void)esp8266_gpio_driver_init();
    (void)esp8266_uart_driver_init();

    s_gpio = esp8266_gpio_device();
    s_console_uart = esp8266_uart_device(BOARD_CONSOLE_UART_ID);

    /* Bring up UART0 serial console at 115200 8N1 */
    struct uc_uart_config uart_cfg = UC_UART_CONFIG_DEFAULT_8N1(BOARD_CONSOLE_BAUD);
    (void)uc_uart_init(s_console_uart, &uart_cfg);

    /* Configure onboard active-low LEDs (GPIO2 & GPIO16) starting OFF */
    struct uc_gpio_config led_cfg = {
        .dir          = UC_GPIO_DIR_OUTPUT,
        .pull         = UC_GPIO_PULL_NONE,
        .initial_high = (BOARD_LED_ACTIVE_LOW != 0U),
    };
    (void)uc_gpio_configure(s_gpio, BOARD_LED_PIN, &led_cfg);
    (void)uc_gpio_configure(s_gpio, BOARD_LED2_PIN, &led_cfg);
}

struct uc_device *board_console_uart(void)
{
    return s_console_uart;
}

struct uc_device *board_gpio(void)
{
    return s_gpio;
}
