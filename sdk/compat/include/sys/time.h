/* libpeos-compat: sys/time.h, over the base's (timeval, gettimeofday). */
#pragma once
#ifdef __cplusplus
extern "C" {
#endif
#include <peos-base/sys/time.h>
#ifdef __cplusplus
}
#endif
#include <time.h>
#ifdef __cplusplus
extern "C" {
#endif
int utimes(const char *path, const struct timeval times[2]);   /* busybox.c, over utimensat */
int settimeofday(const struct timeval *tv, const void *tz);   /* EPERM: the clock is set by the system */
/* the names of the interval timers; PeOS has none (no setitimer): a port
   builds without them (git: NO_STRUCT_ITIMERVAL) */
#define ITIMER_REAL 0
#define ITIMER_VIRTUAL 1
#define ITIMER_PROF 2
/* sums and comparisons of two timevals (Fontconfig's cache) */
#ifndef timercmp
#define timerisset(t) ((t)->tv_sec || (t)->tv_usec)
#define timerclear(t) ((t)->tv_sec = (t)->tv_usec = 0)
#define timercmp(a, b, op) \
    ((a)->tv_sec == (b)->tv_sec ? (a)->tv_usec op (b)->tv_usec : (a)->tv_sec op (b)->tv_sec)
#define timeradd(a, b, r) do { \
        (r)->tv_sec = (a)->tv_sec + (b)->tv_sec; (r)->tv_usec = (a)->tv_usec + (b)->tv_usec; \
        if ((r)->tv_usec >= 1000000) { (r)->tv_sec++; (r)->tv_usec -= 1000000; } \
    } while (0)
#define timersub(a, b, r) do { \
        (r)->tv_sec = (a)->tv_sec - (b)->tv_sec; (r)->tv_usec = (a)->tv_usec - (b)->tv_usec; \
        if ((r)->tv_usec < 0) { (r)->tv_sec--; (r)->tv_usec += 1000000; } \
    } while (0)
#endif
#ifdef __cplusplus
}
#endif
