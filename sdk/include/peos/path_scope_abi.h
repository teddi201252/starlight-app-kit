#pragma once

#include <stdint.h>

/* Path scope: which parts of the filesystem a task may touch.
 *
 * A task starts unrestricted (restricted == 0); the capability masks
 * (FS_READ / FS_WRITE) still apply. Once restricted a task can shrink its
 * scope further but never widen it, and children inherit it. Only its parent
 * can add to it, one folder at a time and with "manage": Starlight, with what
 * the user chose (SYS_PATH_SCOPE_ADD).
 * A grant covers its prefix and everything below it (component boundaries:
 * "/downloads" covers "/downloads/a" but not "/downloadsx"). */

#define PEOS_PATH_READ   1u   /* open for reading, list, stat, chdir, execute */
#define PEOS_PATH_WRITE  2u   /* create, write, truncate, mkdir, unlink, rmdir, rename */
#define PEOS_PATH_RIGHTS_ALL (PEOS_PATH_READ | PEOS_PATH_WRITE)

/* 16 (was 8 until 2026-11-18): Settings has /starlight, /system/config, /esp,
 * the update's folders and the sticks. */
#define PEOS_PATH_MAX_GRANTS 16u
#define PEOS_PATH_MAX_PREFIX 96u

typedef struct {
    uint32_t rights;
    char prefix[PEOS_PATH_MAX_PREFIX];   /* absolute, normalized, NUL terminated */
} peos_path_grant_t;

typedef struct {
    uint32_t restricted;
    uint32_t count;
    peos_path_grant_t grants[PEOS_PATH_MAX_GRANTS];
} peos_path_scope_t;
