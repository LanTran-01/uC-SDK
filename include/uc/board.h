/**
 * @file    board.h
 * @brief   Portable board-support contract.
 * @details Implemented by the active board under `boards/<soc>/<board>/board.c`
 *          so applications can access the console UART and GPIO controller
 *          without hardcoding chip-specific driver symbols.
 */

#ifndef UC_BOARD_H
#define UC_BOARD_H

struct uc_device;

/**
 * @brief   Perform early board-level hardware bring-up.
 * @details Called by SoC startup after clocks, flash cache, and CPU vectors
 *          are ready, before RTOS or application startup.
 */
void board_early_init(void);

/**
 * @brief   Retrieve the primary serial console UART device for this board.
 * @return  Pointer to the initialized console `struct uc_device`, or `NULL`.
 */
struct uc_device *board_console_uart(void);

/**
 * @brief   Retrieve the primary GPIO controller device for this board.
 * @return  Pointer to the initialized GPIO `struct uc_device`, or `NULL`.
 */
struct uc_device *board_gpio(void);

#endif /* UC_BOARD_H */
