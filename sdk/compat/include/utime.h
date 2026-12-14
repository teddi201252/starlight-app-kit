/* libpeos-compat: a file's times (busybox.c, over utimensat). */
#pragma once
#include <sys/types.h>
#include <time.h>
struct utimbuf {
    time_t actime;
    time_t modtime;
};
#ifdef __cplusplus
extern "C" {
#endif
int utime(const char *path, const struct utimbuf *times);
#ifdef __cplusplus
}
#endif
