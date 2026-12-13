/**
 * @file    types.h
 * @brief   Freestanding fixed-width types and bit/alignment helper macros.
 * @details Provides standard fixed-width integer types (MISRA C:2012 Dir 4.6)
 *          and safe parenthesized bit/alignment macros (MISRA C:2012 Rule 20.7)
 *          usable in both C and preprocessed assembly (.S) files.
 */

#ifndef UC_SYS_TYPES_H
#define UC_SYS_TYPES_H

#ifndef __ASSEMBLER__

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/** @brief Saved architecture interrupt-mask key returned by uc_arch_irq_lock(). */
typedef uint32_t uc_irq_key_t;

/** @brief 32-bit hardware memory-mapped register value. */
typedef uint32_t uc_reg32_t;

/** @brief Signed 32-bit SDK status/error code (0 = UC_OK, negative = error). */
typedef int32_t uc_err_t;

#endif /* !__ASSEMBLER__ */

/** @brief Create a 32-bit unsigned bitmask with bit `n` set. */
#define UC_BIT(n)           (1UL << (n))

/** @brief Compute the compile-time element count of a C array. */
#define UC_ARRAY_SIZE(arr)  (sizeof(arr) / sizeof((arr)[0]))

/** @brief Align value `v` down to a power-of-two boundary `a`. */
#define UC_ALIGN_DOWN(v, a) ((v) & ~((a) - 1U))

/** @brief Align value `v` up to a power-of-two boundary `a`. */
#define UC_ALIGN_UP(v, a)   (((v) + ((a) - 1U)) & ~((a) - 1U))

#endif /* UC_SYS_TYPES_H */
