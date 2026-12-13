#include <uc/arch/cpu.h>
#include <uc/driver/gpio.h>
#include <uc/driver/uart.h>
#include <uc/uc_autoconf.h>

#include "board.h"

/* 80 MHz default ESP8266 CPU clock -> 80,000 cycles per millisecond */
#define CPU_CYCLES_PER_MS 80000U

static void delay_ms_busy(uint32_t ms)
{
    for (uint32_t i = 0; i < ms; ++i) {
        uint32_t start = uc_arch_cycle_count();
        while ((uint32_t)(uc_arch_cycle_count() - start) < CPU_CYCLES_PER_MS) {
            /* Busy wait on CPU CCOUNT */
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
        delay_ms_busy(500U);
    }
}
