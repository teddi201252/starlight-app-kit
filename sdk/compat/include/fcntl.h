/* libpeos-compat: fcntl.h for ports, over the base's flags. */
#pragma once
#ifdef __cplusplus
extern "C" {
#endif
#include <peos-base/fcntl.h>
#ifdef __cplusplus
}
#endif
#include <sys/types.h>

#define O_ACCMODE 0x0003
#define O_TEXT 0x0000   /* beside the base's O_BINARY: one kind of file */
#define O_EXCL 0x0080
#define O_NOCTTY 0x0100
#define O_NONBLOCK 0x0800
#define O_DIRECTORY 0x10000
#define O_NOFOLLOW 0x20000
#define O_CLOEXEC 0x80000
/* O_SYNC, O_DSYNC, O_RSYNC: a write is in the file system when it returns,
 * on PeOS always; open takes them and does nothing more (GStreamer's filesink) */
#define O_DSYNC 0x1000
#define O_SYNC 0x101000
#define O_RSYNC O_SYNC
#define F_DUPFD 0
#define F_DUPFD_CLOEXEC 1030
#define F_GETFD 1
#define F_SETFD 2
#define F_GETFL 3
#define F_SETFL 4
#define FD_CLOEXEC 1
/* memfd's seals: PeOS's shared memory has none, fcntl answers EINVAL (as for
 * memory that does not take them); GStreamer's shm allocator asks */
#define F_ADD_SEALS 1033
#define F_GET_SEALS 1034
#define F_SEAL_SEAL 0x0001
#define F_SEAL_SHRINK 0x0002
#define F_SEAL_GROW 0x0004
#define F_SEAL_WRITE 0x0008
/* record locks: PeOS has none, fcntl answers ENOLCK (src/fs.c) */
#define F_GETLK 5
#define F_SETLK 6
#define F_SETLKW 7
#define F_RDLCK 0
#define F_WRLCK 1
#define F_UNLCK 2
struct flock {
    short l_type;
    short l_whence;
    off_t l_start;
    off_t l_len;
    pid_t l_pid;
};
#define AT_FDCWD (-100)
#define AT_SYMLINK_NOFOLLOW 0x100
#define AT_REMOVEDIR 0x200

#ifdef __cplusplus
extern "C" {
#endif
int fcntl(int fd, int cmd, ...);
int creat(const char *path, mode_t mode);
/* Relative to AT_FDCWD or an absolute path only (no directory descriptors). */
int openat(int dirfd, const char *path, int flags, ...);
#ifdef __cplusplus
}
#endif
