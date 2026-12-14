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
#ifdef __cplusplus
}
#endif
