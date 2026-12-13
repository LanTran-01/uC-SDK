/**
 * @file    compiler.h
 * @brief   Compiler abstraction attributes and optimization hints.
 * @details Encapsulates toolchain-specific GCC/Clang extensions in a single
 *          header so the rest of uC-SDK remains portable ISO C11.
 *
 * @note    MISRA C:2012 Dir 4.3 / Rule 1.2 deviation: Compiler attributes and
 *          barriers are isolated exclusively within this abstraction header.
 */

#ifndef UC_SYS_COMPILER_H
#define UC_SYS_COMPILER_H

#if defined(__GNUC__) || defined(__clang__)
#define UC_INLINE            inline
#define UC_ALWAYS_INLINE     static inline __attribute__((always_inline))
#define UC_NOINLINE          __attribute__((noinline))
#define UC_NORETURN          __attribute__((noreturn))
#define UC_PACKED            __attribute__((packed))
#define UC_ALIGNED(n)        __attribute__((aligned(n)))
#define UC_WEAK              __attribute__((weak))
#define UC_USED              __attribute__((used))
#define UC_UNUSED            __attribute__((unused))
#define UC_SECTION(sec_name) __attribute__((section(sec_name)))
#define UC_LIKELY(expr)      __builtin_expect((expr) ? 1 : 0, 1)
#define UC_UNLIKELY(expr)    __builtin_expect((expr) ? 1 : 0, 0)
#define UC_BARRIER()         __asm__ volatile("" ::: "memory")
#else
#define UC_INLINE            inline
#define UC_ALWAYS_INLINE     static inline
#define UC_NOINLINE
#define UC_NORETURN
#define UC_PACKED
#define UC_ALIGNED(n)
#define UC_WEAK
#define UC_USED
#define UC_UNUSED
#define UC_SECTION(sec_name)
#define UC_LIKELY(expr)      (expr)
#define UC_UNLIKELY(expr)    (expr)
#define UC_BARRIER()         do { } while (0)
#endif

/** @brief Helper macro for two-stage stringification. */
#define UC_STRINGIFY_IMPL(x) #x

/** @brief Convert a preprocessor token/macro value into a C string literal. */
#define UC_STRINGIFY(x)      UC_STRINGIFY_IMPL(x)

#endif /* UC_SYS_COMPILER_H */
