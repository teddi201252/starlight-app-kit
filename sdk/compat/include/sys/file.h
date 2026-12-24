/* libpeos-compat: flock, on peos_file_lock (peos/fs_abi.h): the lock is of
 * the program, not of the open file. */
#pragma once

#define LOCK_SH 1
#define LOCK_EX 2
#define LOCK_NB 4
#define LOCK_UN 8

#ifdef __cplusplus
extern "C" {
#endif
int flock(int fd, int op);
#ifdef __cplusplus
}
#endif
