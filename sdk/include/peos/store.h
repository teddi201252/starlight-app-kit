/* PeStore's catalog (release 0.14.0, phase 4): what apps there are, read
 * from https://peoverse.com/store/catalog.json, and whether to trust it.
 *
 * The catalog is static files (docs/release-0.14.0-plan.md, phase 4):
 *   catalog.json       the apps, below
 *   catalog.json.sig   ECDSA P-256 over the SHA-256 of catalog.json (DER,
 *                      as `openssl dgst -sha256 -sign` makes it); the public
 *                      key is in /system/config/store.pub
 *   apps/<id>/...      each app's tar, icon and screenshots, each with its
 *                      SHA-256 in the catalog: a changed file is refused
 *
 *   {"format": 1, "serial": 42, "updated": "2026-11-10", "featured": "lavagna",
 *    "apps": [{"id": "lavagna", "name": "Lavagna", "version": "1.3.0",
 *              "author": "...", "category": "strumenti",
 *              "summary": {"it": "...", "en": "..."},
 *              "description": {"it": "...", "en": "..."},
 *              "capabilities": ["fs.read", "fs.write", "shm"],
 *              "paths": ["/starlight/config/lavagna:rw"],
 *              "min_peos": "0.14.0", "date": "2026-11-08",
 *              "bundle": "Lavagna.app", "size": 1887436,
 *              "tar": "apps/lavagna/1.3.0/lavagna.app.tar", "sha256": "<hex>",
 *              "icon": {"path": "apps/lavagna/icon.png", "sha256": "<hex>"},
 *              "shots": [{"path": "...", "sha256": "<hex>"}]}]}
 *
 * serial (the developer portal, docs/developer-portal-plan.md, phase 4): a
 * number that only grows, from one catalog signed to the next. PeStore keeps
 * the highest it has seen and refuses a lower one, signed well or not: an old
 * catalog cannot bring back an app that was taken away. 0 when missing (the
 * catalogs from before the portal). An app's "author_url" is its developer's
 * page on the portal, kept only when it is an https:// address.
 *
 * "paths" (PeOS 1.0.0, docs/release-1.0.0-plan.md, phase 21): the folders of
 * the app's app.ini, each with r, w or rw, at most 16 of 95 characters; an
 * empty array: only its own folder. Without the key (the catalogs of before)
 * nobody knows, and PeStore says so. The package's app.ini is what Starlight
 * obeys: at the install it may not ask for more than its entry says.
 *
 * Unknown keys are skipped: later catalogs may say more. The parsing is pure
 * (tests/host/test_store.c); store_verify uses mbedTLS. */
#ifndef PEOS_STORE_H
#define PEOS_STORE_H
#ifdef __cplusplus
extern "C" {
#endif

#include <stddef.h>
#include <stdint.h>

#include "peos/path_scope_abi.h"

#define STORE_FORMAT 1
#define STORE_SHOTS_MAX 6

typedef struct {
    char path[192];
    uint8_t sha256[32];
} store_file_t;

/* What an app may do: its capabilities and its folders. */
enum {
    STORE_PATHS_UNKNOWN = 0,    /* nobody says (a catalog of before 1.0.0) */
    STORE_PATHS_SAID = 1,       /* paths[]; none: only its own folder */
    STORE_PATHS_BAD = 2,        /* said, but not in a way this PeOS reads: do not install */
};

typedef struct {
    uint64_t caps;              /* PEOS_CAP_* */
    uint32_t paths_state;       /* STORE_PATHS_* */
    uint32_t npaths;
    peos_path_grant_t paths[PEOS_PATH_MAX_GRANTS];
} store_rights_t;

typedef struct {
    char id[48];
    char name[64];
    char version[24];
    char author[64];
    char author_url[160];       /* the developer's page on the portal (https:// only; "" if none) */
    char category[24];          /* store_category: strumenti, giochi, media, sviluppo, internet... */
    char summary_it[160], summary_en[160];
    char description_it[1024], description_en[1024];
    char news_it[160], news_en[160];   /* what this version changes ("news", optional) */
    char capabilities[480];     /* "fs.read, fs.write, shm", as the catalog has them (every name fits) */
    store_rights_t rights;      /* the same as a mask (the names this PeOS knows), and the folders */
    char min_peos[16];
    uint64_t widgets;          /* how many it has for the desktop (0: none, or a catalog of before) */
    char date[16];
    char bundle[64];            /* the folder in the tar: <Name>.app */
    uint64_t size;
    store_file_t tar;
    store_file_t icon;
    store_file_t shots[STORE_SHOTS_MAX];
    uint32_t nshots;
} store_app_t;

typedef struct {
    uint32_t format;
    uint64_t serial;
    char updated[16];
    char featured[48];
    store_app_t *apps;          /* malloc'd */
    uint32_t count;
} store_catalog_t;

/* 0, or -1 with why in err (English). The catalog is freed with store_catalog_free. */
int store_catalog_parse(const char *json, size_t len, store_catalog_t *out, char *err, size_t errcap);
void store_catalog_free(store_catalog_t *c);
const store_app_t *store_catalog_find(const store_catalog_t *c, const char *id);

/* The rights an app.ini asks for, as Starlight reads them (len bytes, no NUL
 * needed): 0, or -1 with why in err when Starlight would refuse it, or could
 * read it otherwise than here (a line longer than its buffer). */
int store_rights_of_ini(const char *ini, size_t len, store_rights_t *out, char *err, size_t errcap);
/* What `want` has that `base` has not, in *more (paths_state: want's): how
 * many capabilities and folders. A folder is covered by one above it, but
 * for the private places a wide grant leaves out (the Wi-Fi's keys...). The
 * bundle's own folder, read, is always given (bundle: its name, or NULL).
 * A side whose folders nobody says (STORE_PATHS_UNKNOWN) adds none. */
uint32_t store_rights_more(const store_rights_t *base, const store_rights_t *want, const char *bundle,
                           store_rights_t *more);
/* Whether a package may be installed for a catalog's entry: 0, or -1 with
 * why in err, starting with STORE_MORE_ERROR, when it asks for more than the
 * entry says. An entry without folders (UNKNOWN) binds the capabilities only. */
#define STORE_MORE_ERROR "the app asks for more than its page says"
int store_rights_check(const store_rights_t *said, const store_rights_t *package, char *err, size_t errcap);
/* The folders as app.ini writes them ("/a:r,/b:rw"): 0, or -1 when they do
 * not fit in cap; and back (0, or -1 as store_rights_of_ini). */
int store_paths_format(const store_rights_t *r, char *out, size_t cap);
int store_paths_parse(const char *list, store_rights_t *out);

/* A folder in words: which place it is, for the app that asks. */
typedef enum {
    STORE_PLACE_OTHER = 0,      /* none of the known ones: say the path */
    STORE_PLACE_ALL,            /* the whole disk */
    STORE_PLACE_MEDIA,          /* the sticks, /media1... */
    STORE_PLACE_OWN,            /* its own settings, /starlight/config/<id> */
    STORE_PLACE_OWN_APP,        /* its own bundle */
    STORE_PLACE_CONFIG,         /* the desktop's and the other apps' settings */
    STORE_PLACE_WEB,            /* Pegasus's data: the sites, the logins */
    STORE_PLACE_WIFI,           /* the Wi-Fi's keys */
    STORE_PLACE_BLUETOOTH,      /* the Bluetooth's keys */
    STORE_PLACE_DOCUMENTS, STORE_PLACE_PICTURES, STORE_PLACE_MUSIC, STORE_PLACE_VIDEOS, STORE_PLACE_DOWNLOADS,
    STORE_PLACE_RECORDINGS, STORE_PLACE_HOME, STORE_PLACE_TRASH,
    STORE_PLACE_SYSTEM,         /* PeOS's own files */
    STORE_PLACE_APPS,           /* the installed apps */
    STORE_PLACE_COUNT
} store_place_t;
/* The place of path; *alarm (may be NULL) is 1 when these rights on it reach
 * far beyond the app: the whole disk, the keys, the system, the settings of
 * the others. "documents" for STORE_PLACE_DOCUMENTS, "" for OTHER. */
store_place_t store_place_of(const char *path, uint32_t rights, const char *id, const char *bundle, int *alarm);
const char *store_place_name(store_place_t p);
/* What the grant really allows: its rights, without those whose capability
 * (fs.read, fs.write) the app has not. */
uint32_t store_path_rights(const store_rights_t *r, uint32_t i);

/* Versions as "1.10.2": <0, 0, >0 as a is before, the same as, after b. */
int store_version_cmp(const char *a, const char *b);
// This PeOS runs what asks for min_peos: a release candidate ("1.0.0-rc1",
// older than 1.0.0) has what 1.0.0 has.
int store_peos_enough(const char *peos, const char *min_peos);

/* data signed with the private key whose public key (PEM) is pub_pem: 1
 * yes, 0 no (or anything that cannot be read). */
int store_verify(const uint8_t *data, size_t len, const uint8_t *sig, size_t sig_len, const char *pub_pem);
void store_sha256(const void *data, size_t len, uint8_t out[32]);
/* The same a piece at a time (a large download): begin (NULL: no memory),
 * add, end (the hash in out; the state freed). */
void *store_sha256_begin(void);
void store_sha256_add(void *h, const void *data, size_t len);
void store_sha256_end(void *h, uint8_t out[32]);
/* 64 hex digits into 32 bytes: 0, or -1. */
int store_hex32(const char *hex, uint8_t out[32]);

#ifdef __cplusplus
}
#endif
#endif
