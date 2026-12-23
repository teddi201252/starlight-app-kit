/* libpeos-compat: waitpid for a child started with posix_spawn (there is no
 * fork): by its pid, or -1 for any of them (their process descriptors, with
 * peos_wait); a group is ECHILD. A child always "exits": PeOS has no
 * signals. */
#pragma once
#include <signal.h>
#include <sys/types.h>

#define WNOHANG 1
#define WUNTRACED 2

#define WEXITSTATUS(s) (((s) >> 8) & 0xff)
#define WTERMSIG(s) ((s) & 0x7f)
#define WIFEXITED(s) (WTERMSIG(s) == 0)
#define WIFSIGNALED(s) (WTERMSIG(s) != 0 && WTERMSIG(s) != 0x7f)
#define WIFSTOPPED(s) (((s) & 0xff) == 0x7f)
#define WSTOPSIG(s) WEXITSTATUS(s)
#define WCOREDUMP(s) ((s) & 0x80)
#define WIFCONTINUED(s) ((s) == 0xffff)

/* waitid (1.0.0 phase 13, GLib's child watch): P_PID, P_ALL, or P_PIDFD
 * with a descriptor of pidfd_open (<sys/pidfd.h>); WEXITED, with WNOHANG. */
typedef enum { P_ALL = 0, P_PID = 1, P_PGID = 2, P_PIDFD = 3 } idtype_t;
#define WSTOPPED 2
#define WEXITED 4
#define WCONTINUED 8
#define WNOWAIT 0x1000000

#ifdef __cplusplus
extern "C" {
#endif
pid_t waitpid(pid_t pid, int *status, int options);
struct rusage;
pid_t wait4(pid_t pid, int *status, int options, struct rusage *usage);   /* usage: zeros */
pid_t wait(int *status);
int waitid(idtype_t idtype, int id, siginfo_t *info, int options);
#ifdef __cplusplus
}
#endif
