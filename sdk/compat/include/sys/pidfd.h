/* <sys/pidfd.h> (as glibc's, 1.0.0 phase 13: GLib's child watch): a
 * descriptor of a child started with posix_spawn, readable once it has
 * ended (PeOS's own process descriptor, duplicated); waitid(P_PIDFD, ...)
 * then gives how it ended. */
#pragma once
#include <sys/types.h>
#include <sys/wait.h>

#ifdef __cplusplus
extern "C" {
#endif
int pidfd_open(pid_t pid, unsigned int flags);
#ifdef __cplusplus
}
#endif
