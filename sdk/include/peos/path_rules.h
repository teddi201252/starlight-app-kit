#pragma once

#include <stddef.h>
#include <stdint.h>

#include "peos/path_scope_abi.h"

/* The kernel's rules on an app's folders, for the programs that must know
 * them before asking: Starlight (what an app may be given), "Choose a folder"
 * (peos/slui_picker.h), PeStore (what to tell the user). The kernel decides
 * (kernel/security/path_scope.c); this is the same list, and the host test
 * tests/host/test_path_scope.c checks that they agree. Freestanding. */

/* The private places: the rights a grant whose prefix is above them does not
 * give there. The grant must name the place, or something inside. */
static const struct {
    const char *path;
    uint32_t rights;
} peos_path_private[] = {
    { "/system/config/wifi", PEOS_PATH_RIGHTS_ALL },
    { "/system/config/bluetooth", PEOS_PATH_RIGHTS_ALL },
    { "/system/config/remote", PEOS_PATH_RIGHTS_ALL },
    { "/starlight/config/pegasus", PEOS_PATH_RIGHTS_ALL },
    { "/starlight/config/pegasus_bookmarks", PEOS_PATH_RIGHTS_ALL },
    { "/starlight/config/grants", PEOS_PATH_RIGHTS_ALL },   /* what the user gave each app */
    { "/bin", PEOS_PATH_WRITE },
    { "/system", PEOS_PATH_WRITE },
    { "/apps", PEOS_PATH_WRITE },
    { "/esp", PEOS_PATH_WRITE },
    { "/.update", PEOS_PATH_WRITE },
    { "/starlight", PEOS_PATH_WRITE },
};
#define PEOS_PATH_PRIVATE_N (sizeof(peos_path_private) / sizeof(peos_path_private[0]))

/* a is b, or below it (whole names: "/homes" is not below "/home"). */
static inline int peos_path_below(const char *a, const char *b) {
    if (b[0] == '/' && b[1] == '\0') return a[0] == '/';
    size_t i = 0;
    while (b[i] != '\0') {
        if (a[i] != b[i]) return 0;
        i++;
    }
    return a[i] == '\0' || a[i] == '/';
}

/* Absolute and written one way only (no "//", ".", "..", nor a "/" at the
 * end), without control characters (a list or a log would break on them). */
static inline int peos_path_normal(const char *p) {
    if (!p || p[0] != '/') return 0;
    if (p[1] == '\0') return 1;
    size_t start = 1;
    for (size_t i = 1;; i++) {
        unsigned char c = (unsigned char)p[i];
        if (c != '\0' && (c < 0x20u || c == 0x7Fu)) return 0;
        if (c != '/' && c != '\0') continue;
        size_t n = i - start;
        if (n == 0 || (n == 1 && p[start] == '.') || (n == 2 && p[start] == '.' && p[start + 1] == '.')) return 0;
        if (c == '\0') return 1;
        start = i + 1;
    }
}

/* These grants let path be used with one right (PEOS_PATH_READ or _WRITE). */
static inline int peos_path_covered(const peos_path_grant_t *g, uint32_t n, const char *path, uint32_t right) {
    for (uint32_t i = 0; i < n; i++) {
        if (!(g[i].rights & right) || !peos_path_below(path, g[i].prefix)) continue;
        int shut = 0;
        for (size_t k = 0; k < PEOS_PATH_PRIVATE_N && !shut; k++)
            shut = (peos_path_private[k].rights & right) && peos_path_below(path, peos_path_private[k].path) &&
                   !peos_path_below(g[i].prefix, peos_path_private[k].path);
        if (!shut) return 1;
    }
    return 0;
}

/* May the user give an app this folder (or file)? The whole disk, the
 * system's folders and the private ones never, not even to read. */
typedef enum {
    PEOS_GIVE_OK = 0,
    PEOS_GIVE_BAD,       /* not a path */
    PEOS_GIVE_DISK,      /* the whole disk */
    PEOS_GIVE_SYSTEM,
    PEOS_GIVE_PRIVATE,
    PEOS_GIVE_LONG,      /* longer than a grant holds */
} peos_give_t;

static inline peos_give_t peos_path_give(const char *path) {
    static const char *const system[] = { "/system", "/starlight", "/bin", "/apps", "/esp", "/dev" };
    if (!peos_path_normal(path)) return PEOS_GIVE_BAD;
    if (path[1] == '\0') return PEOS_GIVE_DISK;
    for (size_t k = 0; k < PEOS_PATH_PRIVATE_N; k++)
        if (peos_path_private[k].rights == PEOS_PATH_RIGHTS_ALL && peos_path_below(path, peos_path_private[k].path))
            return PEOS_GIVE_PRIVATE;
    if (path[1] == '.') return PEOS_GIVE_SYSTEM;   /* /.update, /.trash */
    for (size_t k = 0; k < sizeof(system) / sizeof(system[0]); k++)
        if (peos_path_below(path, system[k])) return PEOS_GIVE_SYSTEM;
    size_t n = 0;
    while (path[n] != '\0') n++;
    return n < PEOS_PATH_MAX_PREFIX ? PEOS_GIVE_OK : PEOS_GIVE_LONG;
}
