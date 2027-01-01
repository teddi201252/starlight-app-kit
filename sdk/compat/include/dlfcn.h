/* libpeos-compat: dlfcn. PeOS programs are static: nothing is ever loaded
 * from a file. A program may carry the names of what was linked into it, and
 * then finds it by name:
 *   peos_dl_libraries: its libraries, each with its functions. dlopen finds
 *     one by the name of its file, with or without folder, "lib" and ".so":
 *     "libopenal.so", "/x/libopenal.so.1" and "openal" are the same one.
 *   peos_dl_symbols: functions of the program outside any library.
 * dlopen(NULL) and RTLD_DEFAULT: all of them, the program's first, then the
 * libraries in their order. Symbols are sorted by name in C's order.
 * userland/ports/openjdk/dltable.sh makes the tables when a program is
 * linked. A name that is not there: NULL, and dlerror says so. */
#pragma once

#define RTLD_LAZY 0x1
#define RTLD_NOW 0x2
#define RTLD_LOCAL 0x0
#define RTLD_GLOBAL 0x100
#define RTLD_DEFAULT ((void *)0)
#define RTLD_NEXT ((void *)-1)
#define RTLD_NOLOAD 0x4
#define RTLD_NODELETE 0x1000

typedef struct {
    const char *dli_fname;
    void *dli_fbase;
    const char *dli_sname;
    void *dli_saddr;
} Dl_info;

typedef struct {
    const char *name;
    void *addr;
} peos_dl_symbol_t;

typedef struct {
    const char *name;   /* without folder, "lib" and ".so": "openal" */
    const peos_dl_symbol_t *symbols;
    unsigned long count;
} peos_dl_library_t;

#ifdef __cplusplus
extern "C" {
#endif
extern const peos_dl_symbol_t peos_dl_symbols[] __attribute__((weak));
extern const unsigned long peos_dl_symbol_count __attribute__((weak));
extern const peos_dl_library_t peos_dl_libraries[] __attribute__((weak));
extern const unsigned long peos_dl_library_count __attribute__((weak));

void *dlopen(const char *path, int flags);
void *dlsym(void *handle, const char *name);
int dlclose(void *handle);
char *dlerror(void);
int dladdr(const void *addr, Dl_info *info);
#ifdef __cplusplus
}
#endif
