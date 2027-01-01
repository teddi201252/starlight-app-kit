#pragma once

/* One for the program; in a port, one for each thread (libpeos-compat has its
 * own peos_errno_at), so that what open or read says reaches who called. */
#ifdef __cplusplus
extern "C"
#endif
int *peos_errno_at(void);
#define errno (*peos_errno_at())
#define PEOS_ERRNO_AT 1

#define EPERM 1
#define ENOENT 2
#define EIO 5
#define EBADF 9
#define EAGAIN 11
#define ENOMEM 12
#define EACCES 13
#define EEXIST 17
#define ENOTDIR 20
#define EISDIR 21
#define EINVAL 22
#define EMFILE 24
#define ENOTTY 25
#define ENOSPC 28
#define ERANGE 34
#define ENOSYS 38
#define ELOOP 40
#define ENOPROTOOPT 92
