/* libpeos-compat: posix_spawn over peos_spawn, PeOS's own way to start a
 * program (there is no fork). argv and the environment reach the child
 * exactly. The child gets the open descriptors without FD_CLOEXEC (up to
 * 32 besides 0, 1 and 2, below PEOS_COMPAT_CHILD_FDS), as the file actions
 * leave them (dup2, close, open, chdir: done on the parent's numbers,
 * nothing in the parent changes; a 0/1/2 closed by an action is the
 * parent's in the child). addchdir_np gives the child its own working
 * folder (peos_spawn's cwd): opens after it and a relative program path are
 * taken from there. The attributes (signals, groups) mean nothing on PeOS
 * and are accepted. A script starts the interpreter its "#!" line names, as
 * from Orbit. posix_spawnp looks in $PATH (/bin when it is not set). */
#pragma once
#include <sys/types.h>
#include <signal.h>

#define POSIX_SPAWN_RESETIDS      0x01
#define POSIX_SPAWN_SETPGROUP     0x02
#define POSIX_SPAWN_SETSIGDEF     0x04
#define POSIX_SPAWN_SETSIGMASK    0x08
#define POSIX_SPAWN_SETSCHEDPARAM 0x10
#define POSIX_SPAWN_SETSCHEDULER  0x20
#define POSIX_SPAWN_USEVFORK      0x40
#define POSIX_SPAWN_SETSID        0x80

#define PEOS_COMPAT_CHILD_FDS 256   /* the child's numbers posix_spawn looks at */

typedef struct {
    int op;          /* 1 dup2, 2 close, 3 open, 4 chdir */
    int fd;
    int newfd;
    int oflag;
    mode_t mode;
    char *path;
} peos_spawn_action_t;

typedef struct {
    int count, cap;
    peos_spawn_action_t *act;   /* malloc'd: as many as are added */
} posix_spawn_file_actions_t;

typedef struct {
    short flags;
    pid_t pgroup;
    sigset_t sigdefault;
    sigset_t sigmask;
} posix_spawnattr_t;

#ifdef __cplusplus
extern "C" {
#endif
int posix_spawn(pid_t *pid, const char *path, const posix_spawn_file_actions_t *actions,
                const posix_spawnattr_t *attr, char *const argv[], char *const envp[]);
int posix_spawnp(pid_t *pid, const char *file, const posix_spawn_file_actions_t *actions,
                 const posix_spawnattr_t *attr, char *const argv[], char *const envp[]);
int posix_spawn_file_actions_init(posix_spawn_file_actions_t *actions);
int posix_spawn_file_actions_destroy(posix_spawn_file_actions_t *actions);
int posix_spawn_file_actions_adddup2(posix_spawn_file_actions_t *actions, int fd, int newfd);
int posix_spawn_file_actions_addclose(posix_spawn_file_actions_t *actions, int fd);
int posix_spawn_file_actions_addopen(posix_spawn_file_actions_t *actions, int fd, const char *path,
                                     int oflag, mode_t mode);
int posix_spawn_file_actions_addchdir_np(posix_spawn_file_actions_t *actions, const char *path);
int posix_spawn_file_actions_addchdir(posix_spawn_file_actions_t *actions, const char *path);
int posix_spawnattr_init(posix_spawnattr_t *attr);
int posix_spawnattr_destroy(posix_spawnattr_t *attr);
int posix_spawnattr_setflags(posix_spawnattr_t *attr, short flags);
int posix_spawnattr_getflags(const posix_spawnattr_t *attr, short *flags);
int posix_spawnattr_setpgroup(posix_spawnattr_t *attr, pid_t pgroup);
/* no scheduling policies on PeOS: ENOTSUP */
struct sched_param;
int posix_spawnattr_setschedpolicy(posix_spawnattr_t *attr, int policy);
int posix_spawnattr_setschedparam(posix_spawnattr_t *attr, const struct sched_param *param);
int posix_spawnattr_setsigmask(posix_spawnattr_t *attr, const sigset_t *mask);
int posix_spawnattr_setsigdefault(posix_spawnattr_t *attr, const sigset_t *mask);
#ifdef __cplusplus
}
#endif
