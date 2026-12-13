/**
 * @file    errno.h
 * @brief   Standardized negative-convention SDK error codes.
 * @details Functions returning `uc_err_t` (`int32_t`) return `UC_OK` (0) on
 *          success or a negated error code (e.g., `-UC_EINVAL`) on failure.
 *          All codes are explicitly typed as `int32_t` to satisfy MISRA C:2012
 *          Rule 10.1 (unary minus is never applied to an unsigned operand).
 */

#ifndef UC_SYS_ERRNO_H
#define UC_SYS_ERRNO_H

#include <uc/sys/types.h>

#define UC_OK        ((int32_t)0)   /**< Success (no error). */
#define UC_EPERM     ((int32_t)1)   /**< Operation not permitted. */
#define UC_ENOENT    ((int32_t)2)   /**< No such entity or resource. */
#define UC_EIO       ((int32_t)5)   /**< Hardware input/output error. */
#define UC_EAGAIN    ((int32_t)11)  /**< Resource temporarily unavailable. */
#define UC_ENOMEM    ((int32_t)12)  /**< Static table or memory exhausted. */
#define UC_EBUSY     ((int32_t)16)  /**< Device or resource already in use. */
#define UC_ENODEV    ((int32_t)19)  /**< Target device does not exist. */
#define UC_EINVAL    ((int32_t)22)  /**< Invalid parameter value. */
#define UC_ENOSYS    ((int32_t)38)  /**< Operation unsupported on this target. */
#define UC_ETIMEDOUT ((int32_t)110) /**< Operation timed out. */

#endif /* UC_SYS_ERRNO_H */
