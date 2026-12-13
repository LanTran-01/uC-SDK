/**
 * @file    init.h
 * @brief   Public boot-to-application lifecycle hook declarations.
 * @details Declares the weak/overridable entry points invoked in sequence by
 *          SoC startup (`arch/<isa>/mach/<soc>/boot/soc_init.c`):
 *          `board_early_init()` -> `uc_rtos_init()` -> `uc_app_main()`.
 */

#ifndef UC_SYS_INIT_H
#define UC_SYS_INIT_H

/**
 * @brief   Initialize the active RTOS or OSAL backend.
 * @details Weakly defined in SoC boot; overridden by `rtos/<backend>/`.
 */
void uc_rtos_init(void);

/**
 * @brief   Firmware application entry point.
 * @details Implemented by the selected application under `app/<UC_APP>/`.
 */
void uc_app_main(void);

#endif /* UC_SYS_INIT_H */
