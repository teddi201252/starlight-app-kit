/* Atlas, PeOS's package manager (docs/package-manager-plan.md; release
 * 1.0.0, phase 10): libraries and command-line programs, already built,
 * from a signed index. The apps with a window stay PeStore's.
 *
 * The index (static files on the packages' server, like PeStore's catalog):
 *   index.json       the packages, below
 *   index.json.sig   ECDSA P-256 over the SHA-256 of index.json (DER, as
 *                    `openssl dgst -sha256 -sign` makes it); the public key
 *                    is in /system/config/packages.pub (its own key: a key
 *                    lost breaks the packages or the store, not both)
 *   <name>/<version>/<name>-<version>.tar.gz   each package's archive
 *
 *   {"format": 1, "updated": "2026-12-17",
 *    "packages": [{"name": "zlib", "version": "1.3.1",
 *                  "summary": "Compression library (deflate, gzip)",
 *                  "license": "Zlib", "depends": [],
 *                  "size": 123456, "installed_size": 456789,
 *                  "tar": "zlib/1.3.1/zlib-1.3.1.tar.gz", "sha256": "<hex>"}]}
 *
 * A package's archive: a gzip'd tar of one folder, <name>-<version>/, with
 * its package.ini and the files as they go in /packages/<name>/<version>/
 * (bin/, include/, lib/, share/...); its symbolic links stay inside it.
 *
 *   name=zlib
 *   version=1.3.1
 *   summary=Compression library (deflate, gzip)
 *   license=Zlib
 *   depends=
 *   view=bin include lib
 *
 * The view: /packages/bin, /packages/include, /packages/lib (and
 * /packages/lib/pkgconfig) hold links to what the installed packages have
 * there, one link for each name in those folders (lib/pkgconfig: each
 * file), so PATH, the compiler and pkg-config find them in one place. view=
 * says which of the package's folders go in the view (bin include lib when
 * not said; the compiler's package shows only bin). A name two packages
 * want is refused at the second's install.
 *
 * Installing is done so that nothing half there is ever in the view: the
 * archive is downloaded beside (/packages/.downloads), checked against the
 * index's SHA-256, unpacked in /packages/.incoming, moved to
 * /packages/<name>/<version>, and only then linked. Removing unlinks first.
 * atlas_repair takes away what an interrupted run left (those two folders,
 * links that lead nowhere).
 *
 * Parsing and the plan of an install are pure (tests/host/test_atlas.c);
 * the rest works on the files through libpeos, on PeOS and on the host. */
#ifndef PEOS_ATLAS_H
#define PEOS_ATLAS_H
#ifdef __cplusplus
extern "C" {
#endif

#include <stddef.h>
#include <stdint.h>

#define ATLAS_FORMAT 1
#define ATLAS_DEPENDS_MAX 12
#define ATLAS_ROOT "/packages"
#define ATLAS_CONFIG "/system/config/atlas.cfg"     /* url=https://packages.peoverse.com/ */
#define ATLAS_PUBKEY "/system/config/packages.pub"
#define ATLAS_URL_DEFAULT "https://packages.peoverse.com/"

typedef struct {
    char name[48];
    char version[32];
    char summary[160];
    char license[48];
    char depends[ATLAS_DEPENDS_MAX][48];
    uint32_t ndepends;
    uint64_t size;              /* the archive's bytes */
    uint64_t installed_size;    /* unpacked */
    char tar[192];              /* the archive, from the index's folder */
    uint8_t sha256[32];
} atlas_pkg_t;

typedef struct {
    uint32_t format;
    char updated[16];
    atlas_pkg_t *pkgs;          /* malloc'd */
    uint32_t count;
} atlas_index_t;

/* 0, or -1 with why in err (English). Unknown keys are skipped. Names are
 * [a-z0-9][a-z0-9+._-]*, versions [0-9A-Za-z.+_-]+; a package that names a
 * dependency the index does not have is refused. Freed with
 * atlas_index_free. */
int atlas_index_parse(const char *json, size_t len, atlas_index_t *out, char *err, size_t errcap);
void atlas_index_free(atlas_index_t *ix);
const atlas_pkg_t *atlas_index_find(const atlas_index_t *ix, const char *name);
int atlas_name_ok(const char *name);
int atlas_version_ok(const char *version);

/* A package.ini (the archive's, or an installed one's). */
typedef struct {
    char name[48];
    char version[32];
    char summary[160];
    char license[48];
    char depends[ATLAS_DEPENDS_MAX][48];
    uint32_t ndepends;
    char view[64];              /* "bin include lib" */
} atlas_info_t;

/* 0, or -1 (no name or version, or a bad one). */
int atlas_info_parse(const char *text, size_t len, atlas_info_t *out);

/* What installing `name` means: the packages to fetch, dependencies first,
 * none already installed at the index's version (installed: names and
 * versions, n of them). 0 with the order in out (count in *nout), or -1
 * with err: a name the index does not have, a loop, too many. */
int atlas_plan(const atlas_index_t *ix, const char *name, const atlas_info_t *installed, uint32_t ninstalled,
               const atlas_pkg_t **out, uint32_t cap, uint32_t *nout, char *err, size_t errcap);

/* The installed packages (/packages/<name>/<version>/package.ini; one
 * version of a name: the newest when an interrupted upgrade left two).
 * The count, or -1. root: ATLAS_ROOT, another one on the host. */
int atlas_installed(const char *root, atlas_info_t *out, uint32_t cap);

/* The view for an installed package: its links made (0), or -1 with err
 * (a name another package has: nothing linked). */
int atlas_link(const char *root, const atlas_info_t *pkg, char *err, size_t errcap);
/* Its links taken away (the ones that lead into it). */
void atlas_unlink(const char *root, const atlas_info_t *pkg);
/* What an interrupted run left: <root>/.incoming and .downloads, links of the view
 * that lead nowhere. The number of things taken away. */
int atlas_repair(const char *root);
/* /packages/<name>/<version> removed (after atlas_unlink). 0, or -1. */
int atlas_remove_files(const char *root, const atlas_info_t *pkg);

/* Unpacks a package's archive (a .tar.gz file, already checked) into
 * <root>/<name>/<version> through <root>/.incoming. 0, or -1 with err. */
int atlas_unpack(const char *root, const char *archive, const char *name, const char *version, char *err, size_t errcap);

#ifdef __cplusplus
}
#endif
#endif
