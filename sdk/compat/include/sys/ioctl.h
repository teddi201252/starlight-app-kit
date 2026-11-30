/* libpeos-compat: ioctl. PeOS has no ioctl (native calls instead): it
 * fails with ENOTTY, except FIONBIO on a socket (its O_NONBLOCK, as fcntl).
 * FIONREAD (the bytes waiting) is not known: ENOTTY too. */
#pragma once
#include <sys/ioccom.h>

#define FIONBIO _IOW('f', 126, int)
#define FIONREAD _IOR('f', 127, int)

#ifdef __cplusplus
extern "C" {
#endif
int ioctl(int fd, unsigned long request, ...);
#ifdef __cplusplus
}
#endif
