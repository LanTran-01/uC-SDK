#ifndef UC_BOARD_H
#define UC_BOARD_H

struct uc_device;

/* Early board initialization called from SoC boot before RTOS/app startup */
void board_early_init(void);

/* Accessors for standard board peripherals */
struct uc_device *board_console_uart(void);
struct uc_device *board_gpio(void);

#endif /* UC_BOARD_H */
