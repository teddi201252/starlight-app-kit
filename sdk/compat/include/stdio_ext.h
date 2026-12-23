/* libpeos-compat: what a stream's buffer holds, as musl's stdio_ext.h and
 * the names gnulib knows of it (GNU m4, Bison). */
#pragma once
#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

#define FSETLOCKING_QUERY 0
#define FSETLOCKING_INTERNAL 1
#define FSETLOCKING_BYCALLER 2

void _flushlbf(void);
int __fsetlocking(FILE *stream, int type);
int __fwriting(FILE *stream);
int __freading(FILE *stream);
int __freadable(FILE *stream);
int __fwritable(FILE *stream);
int __flbf(FILE *stream);
size_t __fbufsize(FILE *stream);
size_t __fpending(FILE *stream);
int __fpurge(FILE *stream);
void __fseterr(FILE *stream);
size_t __freadahead(FILE *stream);
const char *__freadptr(FILE *stream, size_t *size);
void __freadptrinc(FILE *stream, size_t n);

#ifdef __cplusplus
}
#endif
