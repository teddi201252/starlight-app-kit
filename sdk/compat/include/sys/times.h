/* libpeos-compat: the process's times (busybox.c): its CPU time as user
 * time, in clock ticks of 100 a second (sysconf(_SC_CLK_TCK)). */
#pragma once
#include <sys/types.h>
typedef long clock_t;
struct tms {
    clock_t tms_utime;
    clock_t tms_stime;
    clock_t tms_cutime;
    clock_t tms_cstime;
};
#ifdef __cplusplus
extern "C" {
#endif
clock_t times(struct tms *t);
#ifdef __cplusplus
}
#endif
