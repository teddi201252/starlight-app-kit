/* libpeos-compat: <err.h> (1.0.0 phase 13: libepoxy): a message on stderr
 * with the program's name, and for err/errx the end of the program. */
#pragma once
#include <stdarg.h>

#ifdef __cplusplus
extern "C" {
#endif
void warn(const char *fmt, ...);
void warnx(const char *fmt, ...);
void vwarn(const char *fmt, va_list ap);
void vwarnx(const char *fmt, va_list ap);
__attribute__((noreturn)) void err(int code, const char *fmt, ...);
__attribute__((noreturn)) void errx(int code, const char *fmt, ...);
__attribute__((noreturn)) void verr(int code, const char *fmt, va_list ap);
__attribute__((noreturn)) void verrx(int code, const char *fmt, va_list ap);
#ifdef __cplusplus
}
#endif
