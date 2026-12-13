/**
 * @file    main.c
 * @brief   Bare-metal LED blinky and UART heartbeat starter application.
 * @details Demonstrates pure portable application code: depends only on
 *          `include/uc/` and `board.h` without touching chip registers.
 */

#include <uc/arch/cpu.h>
#include <uc/driver/gpio.h>
#include <uc/driver/uart.h>
#include <uc/sys/init.h>
#include <uc/uc_autoconf.h>

#include "board.h"

/** @brief CPU cycles per millisecond at ESP8266's default 80 MHz clock. */
#define CPU_CYCLES_PER_MS 80000U

/** @brief LED toggle period in milliseconds. */
#define BLINK_PERIOD_MS   500U

/**
 * @brief   Busy-wait delay using the 32-bit wrap-safe CPU cycle counter.
 * @param   ms  Number of milliseconds to delay.
 */
static void delay_ms_busy(uint32_t ms)
{
    for (uint32_t i = 0U; i < ms; ++i) {
        uint32_t start = uc_arch_cycle_count();
        while ((uint32_t)(uc_arch_cycle_count() - start) < CPU_CYCLES_PER_MS) {
            /* Wait for 1 ms of CPU cycles */
        }
    }
}

void uc_app_main(void)
{
    struct uc_device *uart = board_console_uart();
    struct uc_device *gpio = board_gpio();

    (void)uc_uart_puts(uart, "\nuC-SDK blinky started on board: " CONFIG_UC_BOARD_NAME "\n");

    for (;;) {
        (void)uc_gpio_toggle(gpio, BOARD_LED_PIN);
        (void)uc_uart_puts(uart, "blink\n");
        delay_ms_busy(BLINK_PERIOD_MS);
    }
}
