#ifndef UC_SYS_ERRNO_H
#define UC_SYS_ERRNO_H

#define UC_OK        0
#define UC_EPERM     1  /* Operation not permitted */
#define UC_ENOENT    2  /* No such entity */
#define UC_EIO       5  /* I/O error */
#define UC_EAGAIN    11 /* Resource temporarily unavailable */
#define UC_ENOMEM    12 /* Out of memory */
#define UC_EBUSY     16 /* Device or resource busy */
#define UC_ENODEV    19 /* No such device */
#define UC_EINVAL    22 /* Invalid argument */
#define UC_ENOSYS    38 /* Function not implemented */
#define UC_ETIMEDOUT 110 /* Operation timed out */

#endif /* UC_SYS_ERRNO_H */
