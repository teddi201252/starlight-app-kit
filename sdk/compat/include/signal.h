/* libpeos-compat: signals. PeOS has none: a handler is kept and called only
 * by raise(), except SIGSEGV, SIGBUS, SIGFPE and SIGILL, which a thread's own
 * faults are (faults.c, with the "jit" capability). raise(SIGABRT) and the
 * like end the process. */
#pragma once
#include <sys/types.h>
typedef int sig_atomic_t;
typedef void (*sighandler_t)(int);
typedef unsigned long sigset_t;
#define SIG_DFL ((sighandler_t)0)
#define SIG_IGN ((sighandler_t)1)
#define SIG_ERR ((sighandler_t)-1)
#define SIGHUP 1
#define SIGINT 2
#define SIGQUIT 3
#define SIGILL 4
#define SIGTRAP 5
#define SIGABRT 6
#define SIGBUS 7
#define SIGFPE 8
#define SIGKILL 9
#define SIGSEGV 11
#define SIGPIPE 13
#define SIGALRM 14
#define SIGTERM 15
#define SIGCHLD 17
#define SIGSYS 31
#define SIGUSR1 10
#define SIGUSR2 12
#define NSIG 32
/* The fault's details, for code that declares a handler of the sa_sigaction
 * kind (faults.c fills it, with a ucontext_t). waitid fills
 * si_pid, si_code (CLD_*) and si_status for a child that ended. */
typedef struct {
    int si_signo;
    int si_errno;
    int si_code;
    void *si_addr;
    int si_pid;
    unsigned si_uid;
    int si_status;
} siginfo_t;
#define SI_KERNEL 0x80
#define SEGV_MAPERR 1
#define SEGV_ACCERR 2
#define BUS_ADRALN 1
#define BUS_ADRERR 2
#define BUS_OBJERR 3
#define FPE_INTDIV 1
#define FPE_INTOVF 2
#define FPE_FLTDIV 3
#define FPE_FLTOVF 4
#define FPE_FLTUND 5
#define FPE_FLTRES 6
#define FPE_FLTINV 7
#define FPE_FLTSUB 8
#define ILL_ILLOPC 1
#define ILL_ILLOPN 2
#define CLD_EXITED 1
#define CLD_KILLED 2
#define CLD_DUMPED 3
#define CLD_TRAPPED 4
#define CLD_STOPPED 5
#define CLD_CONTINUED 6
/* sigaction (gnu_make.c): the handler is signal()'s, the flags and mask
 * kept. A handler runs when the program raises the signal itself, for a
 * thread's own faults, and SIGCHLD's when a child of posix_spawn ends during
 * pselect: no other signal arrives on PeOS. */
struct sigaction {
    union {
        sighandler_t sa_handler;
        void (*sa_sigaction)(int, siginfo_t *, void *);
    };
    sigset_t sa_mask;
    int sa_flags;
    void (*sa_restorer)(void);
};
#define SA_NOCLDSTOP 0x1
#define SA_NOCLDWAIT 0x2
#define SA_SIGINFO 0x4
#define SA_ONSTACK 0x08000000
#define SA_RESTART 0x10000000
#define SA_NODEFER 0x40000000
#define SA_RESETHAND 0x80000000
#define SIGCONT 18
#define SIGSTOP 19
#define SIGTSTP 20
#define SIGTTIN 21
#define SIGTTOU 22
#define SIGURG 23
#define SIGXCPU 24
#define SIGXFSZ 25
#define SIGVTALRM 26
#define SIGPROF 27
#define SIGWINCH 28
#define SIGIO 29
#define SIGPWR 30
#define SIG_BLOCK 0
#define SIG_UNBLOCK 1
#define SIG_SETMASK 2
#ifdef __cplusplus
extern "C" {
#endif
sighandler_t signal(int sig, sighandler_t handler);
int raise(int sig);
int kill(pid_t pid, int sig);
int sigemptyset(sigset_t *set);
int sigfillset(sigset_t *set);
int sigaddset(sigset_t *set, int sig);
int sigdelset(sigset_t *set, int sig);
int sigismember(const sigset_t *set, int sig);
/* No signals arrive on PeOS: the mask is kept, nothing else. */
int sigprocmask(int how, const sigset_t *set, sigset_t *old);
int sigpending(sigset_t *set);
int pthread_sigmask(int how, const sigset_t *set, sigset_t *old);   /* the same, for one thread */
int sigaction(int sig, const struct sigaction *act, struct sigaction *old);
/* Where a fault's handler set with SA_ONSTACK runs, for the calling thread:
 * at least 16 KB, or the thread's own stack is used. */
#ifndef __PEOS_STACK_T
#define __PEOS_STACK_T
typedef struct {
    void *ss_sp;
    int ss_flags;
    unsigned long ss_size;
} stack_t;
#endif
#define SS_ONSTACK 1
#define SS_DISABLE 2
#define MINSIGSTKSZ 2048
#define SIGSTKSZ 32768
int sigaltstack(const stack_t *ss, stack_t *old);
int sigsuspend(const sigset_t *mask);
int sigisemptyset(const sigset_t *set);
int killpg(pid_t pgrp, int sig);
int siginterrupt(int sig, int flag);
#ifdef __cplusplus
}
#endif

