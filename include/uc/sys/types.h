#ifndef UC_SYS_TYPES_H
#define UC_SYS_TYPES_H

#ifndef __ASSEMBLER__

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef uint32_t uc_irq_key_t;
typedef uint32_t uc_reg32_t;

#endif /* !__ASSEMBLER__ */

#define UC_BIT(n)          (1UL << (n))
#define UC_ARRAY_SIZE(arr) (sizeof(arr) / sizeof((arr)[0]))
#define UC_ALIGN_DOWN(v, a) ((v) & ~((a) - 1U))
#define UC_ALIGN_UP(v, a)   (((v) + ((a) - 1U)) & ~((a) - 1U))

#endif /* UC_SYS_TYPES_H */
