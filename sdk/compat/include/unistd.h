/* libpeos-compat: unistd.h for ports, over the base's. */
#pragma once
#ifdef __cplusplus
extern "C" {
#endif
#include <peos-base/unistd.h>
#ifdef __cplusplus
}
#endif
#include <sys/types.h>

#define _POSIX_VERSION 200809L
#define _POSIX_THREADS 200809L
#define _POSIX_TIMEOUTS 200809L
#define _POSIX_MONOTONIC_CLOCK 200809L
#define _POSIX_TIMERS 200809L
#define _POSIX_SEMAPHORES -1
#define _POSIX_READER_WRITER_LOCKS 200809L
#ifndef SEEK_SET
#define SEEK_SET 0
#define SEEK_CUR 1
#define SEEK_END 2
#endif
#define STDIN_FILENO 0
#define STDOUT_FILENO 1
#define STDERR_FILENO 2
#define F_OK 0
/* lockf: always granted (one program per file for now, as flock) */
#define F_ULOCK 0
#define F_LOCK 1
#define F_TLOCK 2
#define F_TEST 3
#define R_OK 4
#define W_OK 2
#define X_OK 1
#define _SC_NPROCESSORS_CONF 83
#define _SC_NPROCESSORS_ONLN 84
#define _SC_PAGESIZE 30
#define _SC_PAGE_SIZE _SC_PAGESIZE
#define _SC_CLK_TCK 2
#define _SC_IOV_MAX 60
#define _SC_ARG_MAX 0
#define _SC_GETGR_R_SIZE_MAX 69
#define _SC_GETPW_R_SIZE_MAX 70
#define _SC_PHYS_PAGES 85
#define _SC_AVPHYS_PAGES 86
#define _PC_PATH_MAX 4

#ifdef __cplusplus
extern "C" {
#endif
__attribute__((noreturn)) void _exit(int status);
pid_t getpid(void);
extern char **environ;   /* the environment (busybox.c); a child gets it with posix_spawn */
pid_t gettid(void);   /* the thread's id (PeOS's task id) */
uid_t getuid(void);
uid_t geteuid(void);
gid_t getgid(void);
gid_t getegid(void);
long sysconf(int name);
long pathconf(const char *path, int name);
int access(const char *path, int mode);
int lockf(int fd, int cmd, off_t len);
int usleep(unsigned int usec);
unsigned int sleep(unsigned int sec);
ssize_t readlink(const char *path, char *buf, size_t size);
int symlink(const char *target, const char *linkpath);
int link(const char *oldpath, const char *newpath);
int rmdir(const char *path);
int truncate(const char *path, off_t length);
int ftruncate(int fd, off_t length);
int fsync(int fd);
/* At a position, the file's own left where it was (one at a time in the
 * process: they move it and put it back). */
ssize_t pread(int fd, void *buf, size_t count, off_t offset);
ssize_t pwrite(int fd, const void *buf, size_t count, off_t offset);
int dup(int fd);
int dup2(int fd, int fd2);
int pipe(int fds[2]);
int gethostname(char *name, size_t len);
int getpagesize(void);
/* random bytes from the kernel (peos_random), at most 256 a call */
int getentropy(void *buf, size_t len);
/* PeOS starts programs with spawn: no fork (ENOSYS). exec* start the
 * program, wait for it and exit with its code (busybox.c): the same for
 * the caller, but for the pid. */
pid_t fork(void);
pid_t getppid(void);
int execv(const char *path, char *const argv[]);
int execve(const char *path, char *const argv[], char *const envp[]);
int execvpe(const char *file, char *const argv[], char *const envp[]);
int execl(const char *path, const char *arg, ...);
int execlp(const char *file, const char *arg, ...);
int execle(const char *path, const char *arg, ...);
int dup3(int fd, int fd2, int flags);
int pipe2(int fds[2], int flags);
unsigned int alarm(unsigned int seconds);
int pause(void);
pid_t getpgrp(void);
pid_t getpgid(pid_t pid);
int setpgid(pid_t pid, pid_t pgid);
pid_t setsid(void);
pid_t getsid(pid_t pid);
pid_t tcgetpgrp(int fd);
int tcsetpgrp(int fd, pid_t pgrp);
extern char *optarg;
extern int optind, opterr, optopt;
int getopt(int argc, char *const argv[], const char *optstring);
int chown(const char *path, uid_t uid, gid_t gid);
int lchown(const char *path, uid_t uid, gid_t gid);
int fchown(int fd, uid_t uid, gid_t gid);
void sync(void);
int setuid(uid_t uid);
int seteuid(uid_t uid);
int setgid(gid_t gid);
int setegid(gid_t gid);
int chroot(const char *path);
int fchdir(int fd);
char *ttyname(int fd);
char *getpass(const char *prompt);   /* the prompt to stderr, a line of stdin (getpass.c) */
#ifdef __cplusplus
}
#endif

/* GNU make's (gnu_make.c): confstr knows _CS_PATH ("/bin", where PeOS's
 * programs are); eaccess is access and getlogin is "peos" (one user on PeOS). */
#define _CS_PATH 0
#ifdef __cplusplus
extern "C" {
#endif
size_t confstr(int name, char *buf, size_t len);
int eaccess(const char *path, int mode);
char *getlogin(void);   /* getpwuid's name */
#ifdef __cplusplus
}
#endif
