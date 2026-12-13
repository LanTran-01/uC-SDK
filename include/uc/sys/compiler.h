#ifndef UC_SYS_COMPILER_H
#define UC_SYS_COMPILER_H

#if defined(__GNUC__) || defined(__clang__)
#define UC_INLINE        inline
#define UC_ALWAYS_INLINE static inline __attribute__((always_inline))
#define UC_NOINLINE      __attribute__((noinline))
#define UC_NORETURN      __attribute__((noreturn))
#define UC_PACKED        __attribute__((packed))
#define UC_ALIGNED(n)    __attribute__((aligned(n)))
#define UC_WEAK          __attribute__((weak))
#define UC_USED          __attribute__((used))
#define UC_UNUSED        __attribute__((unused))
#define UC_SECTION(s)    __attribute__((section(s)))
#define UC_LIKELY(x)     __builtin_expect(!!(x), 1)
#define UC_UNLIKELY(x)   __builtin_expect(!!(x), 0)
#define UC_BARRIER()     __asm__ volatile("" ::: "memory")
#else
#define UC_INLINE        inline
#define UC_ALWAYS_INLINE static inline
#define UC_NOINLINE
#define UC_NORETURN
#define UC_PACKED
#define UC_ALIGNED(n)
#define UC_WEAK
#define UC_USED
#define UC_UNUSED
#define UC_SECTION(s)
#define UC_LIKELY(x)     (x)
#define UC_UNLIKELY(x)   (x)
#define UC_BARRIER()     do { } while (0)
#endif

#define UC_STRINGIFY_IMPL(x) #x
#define UC_STRINGIFY(x)      UC_STRINGIFY_IMPL(x)

#endif /* UC_SYS_COMPILER_H */
