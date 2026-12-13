/**
 * @file    main.c
 * @brief   Bare-metal UART0 interactive character echo console.
 * @details Prints a startup banner identifying the active board and echoes
 *          received bytes back over the board's primary console UART.
 */

#include <uc/driver/uart.h>
#include <uc/sys/errno.h>
#include <uc/sys/init.h>
#include <uc/uc_autoconf.h>

#include "board.h"

void uc_app_main(void)
{
    struct uc_device *uart = board_console_uart();

    (void)uc_uart_puts(uart, "\n=== uC-SDK UART Console ===\n");
    (void)uc_uart_puts(uart, "Board: " CONFIG_UC_BOARD_NAME "\n");
    (void)uc_uart_puts(uart, "Type characters to echo:\n> ");

    for (;;) {
        uint8_t ch = 0U;
        if (uc_uart_getc(uart, &ch) == UC_OK) {
            if ((ch == (uint8_t)'\r') || (ch == (uint8_t)'\n')) {
                (void)uc_uart_puts(uart, "\n> ");
            } else {
                (void)uc_uart_putc(uart, ch);
            }
        }
    }
}
