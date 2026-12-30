/* Installing an app bundle from a tar stream (release 0.14.0, phase 4;
 * appget's, now shared with PeStore). The tar holds one <Name>.app folder
 * with its app.ini; it is unpacked beside the apps, in <apps>/.incoming,
 * and moved to <apps>/<Name>.app only once whole and, when asked, only if
 * its SHA-256 is the one expected: the dock never sees half an app, nor
 * one changed on the way. An installed bundle of the same name is replaced.
 *
 *   appinstall_t *ai = appinstall_begin("/apps");
 *   ...each piece of the download: appinstall_feed(ai, data, len)...
 *   appinstall_finish(ai, sha256_or_NULL)  -> 0, or -1 with ai->error
 *   appinstall_free(ai);
 *
 * accept, when set before appinstall_finish, looks at the bundle once it is
 * whole and before it goes among the apps: the last word on what it asks for
 * (PeStore's installs: no more than the catalog said, peos/store.h).
 *
 * A package of Atlas (peos/atlas.h) the same way: appinstall_begin_package
 * wants one top folder of that exact name with a package.ini, keeps the
 * symbolic links that stay inside it, and moves it to the target given.
 */
#ifndef PEOS_APPINSTALL_H
#define PEOS_APPINSTALL_H
#ifdef __cplusplus
extern "C" {
#endif

#include <stddef.h>
#include <stdint.h>

typedef struct appinstall appinstall_t;

struct appinstall {
    char apps[128];             /* where the apps are: /apps */
    char incoming[160];         /* <apps>/.incoming */
    char bundle[128];           /* the one top folder, <Name>.app */
    char error[128];            /* why it failed (English, for logs) */
    char top[128];              /* a package: the top folder it must have ("" for an app) */
    char manifest[32];          /* the file the top folder must hold: app.ini, package.ini */
    char target[256];           /* a package: where the top folder goes ("" for an app) */
    uint64_t bytes;             /* fed so far */
    uint32_t files;
    int replaced;               /* finish: a bundle of that name was there */
    void *priv;                 /* the tar reader and the hash */
    /* manifest: the unpacked app.ini's path. 0 to go on, or -1 with why in err. */
    int (*accept)(void *user, const char *manifest, char *err, size_t errcap);
    void *accept_user;
};

/* NULL: no memory, or the incoming folder cannot be made. */
appinstall_t *appinstall_begin(const char *apps_dir);
/* A package's archive: the top folder must be `top` (zlib-1.3.1), it is
 * unpacked in <staging_dir>/.incoming and moved to target
 * (/packages/zlib/1.3.1), which must not be there yet. NULL: no memory, or
 * the incoming folder cannot be made. */
appinstall_t *appinstall_begin_package(const char *staging_dir, const char *top, const char *target);
/* 0 go on, 1 the archive ended, -1 broken (ai->error). */
int appinstall_feed(appinstall_t *ai, const uint8_t *data, size_t len);
/* The bundle into place. sha256: 32 bytes the whole stream must hash to,
 * or NULL. 0, or -1 with ai->error (nothing installed). */
int appinstall_finish(appinstall_t *ai, const uint8_t *sha256);
/* Frees; before appinstall_finish, gives up (the incoming folder goes). */
void appinstall_free(appinstall_t *ai);
/* Removes an installed bundle (<apps>/<Name>.app). 0, or -1. */
int appinstall_remove(const char *apps_dir, const char *bundle);

#ifdef __cplusplus
}
#endif
#endif
