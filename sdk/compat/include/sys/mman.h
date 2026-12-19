/* libpeos-compat: sys/mman.h for ports. Anonymous private memory (PeOS's
 * mmap; PROT_NONE reserves without pages), and MAP_SHARED views of shared
 * memory from shm_open (peos_shm_view). A mapping of a file fails with
 * ENODEV: the native ways are peos_shm_map_fd and peos_gpu_bo_map. */
#pragma once
#include <stddef.h>
#include <sys/types.h>

#define PROT_NONE 0x0
#define PROT_READ 0x1
#define PROT_WRITE 0x2
#define PROT_EXEC 0x4
#define MAP_SHARED 0x01
#define MAP_PRIVATE 0x02
#define MAP_FIXED 0x10
#define MAP_ANONYMOUS 0x20
#define MAP_ANON MAP_ANONYMOUS
#define MAP_NORESERVE 0x4000
#define MAP_FAILED ((void *)-1)
#define MAP_FILE 0   /* the BSD spelling of "not anonymous": nothing to set */
/* Advice only (madvise does nothing with it); GCC's cc1plus reads its
 * module files with MADV_RANDOM. */
#define MADV_NORMAL 0
#define MADV_RANDOM 1
#define MADV_SEQUENTIAL 2
#define MADV_WILLNEED 3
#define MADV_DONTNEED 4
/* MADV_DONTNEED and MADV_FREE give the pages back (peos_mrelease): the next
 * touch finds zeroed ones (1.0.0 phase 13: WebKit's libpas). */
#define MADV_FREE 8

#ifdef __cplusplus
extern "C" {
#endif
void *mmap(void *addr, size_t len, int prot, int flags, int fd, off_t off);
int munmap(void *addr, size_t len);
int mprotect(void *addr, size_t len, int prot);
/* Shared views are the memory itself: nothing to write back. */
#define MS_ASYNC 1
#define MS_INVALIDATE 2
#define MS_SYNC 4
int msync(void *addr, size_t len, int flags);
int madvise(void *addr, size_t len, int advice);
/* PeOS does not swap: memory is always locked in. */
int mlock(const void *addr, size_t len);
int munlock(const void *addr, size_t len);
/* Names live in this program only (PeOS's shared memory has none): enough
 * for a program that names an object, unlinks it and keeps the descriptor.
 * The object is 0 bytes until ftruncate. Needs the "shm" capability. */
/* Which pages are there: every one of a mapping (PeOS does not say). */
int mincore(void *addr, size_t len, unsigned char *vec);
int shm_open(const char *name, int oflag, mode_t mode);
int shm_unlink(const char *name);
/* Shared memory without a name (1.0.0 phase 13: memory WebKit's processes
 * pass to each other over a local socket): 0 bytes until ftruncate, the
 * name not kept. Sealing is not there: MFD_ALLOW_SEALING is refused. */
#define MFD_CLOEXEC 0x1u
#define MFD_ALLOW_SEALING 0x2u
int memfd_create(const char *name, unsigned int flags);
#ifdef __cplusplus
}
#endif
