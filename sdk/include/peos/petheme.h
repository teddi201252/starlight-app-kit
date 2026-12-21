#pragma once
#ifdef __cplusplus
extern "C" {
#endif
/* A theme to export and import (release 0.16.0, phase 8): a .petheme file
 * is an uncompressed tar (ustar) with
 *   theme.ini   name=, author=, description=, version=, min_peos=, mode=day|night,
 *               color.<key>=r,g,b,a (the keys of theme.cfg: the colours
 *               of its mode), color-d.<key>, color-n.<key> (its own colours
 *               by day and by night, for Settings' Day or night; a mode
 *               without them is PeOS's palette), font=<a name,
 *               not a path>, animations=0|1, animation_speed=10..100,
 *               cursor_theme=soft|image, background=<file>, cursor=<file>
 *               background-n=<file> (its background at night: with Day
 *               or night, docs/skin-colors-plan.md, phase 17; without
 *               it the night has the day's)
 *               skin=yes (the theme has its own skin: skin/skin.cfg)
 *   <the files theme.ini names> (the background, the cursor image)
 *   skin/<file>  the skin's recipe, skin/skin.cfg, and the files it names
 *               (.png .svg .ttf .otf .txt), one level only
 *               (docs/skin-colors-plan.md, phase 7)
 * A .petheme comes from outside: only theme.ini and the files it names are
 * read; names are plain (no folders but skin/, no ".."), theme.ini at most
 * 16 KiB, a file at most 16 MiB, the skin at most PETHEME_SKIN_FILES_MAX
 * files and PETHEME_SKIN_TOTAL_MAX bytes, values checked. Plain C, no system calls: the host
 * test builds it (tests/host/test_petheme.c). */

#include <stddef.h>
#include <stdint.h>

#define PETHEME_COLORS_MAX 32u
#define PETHEME_INI_MAX (16u * 1024u)
#define PETHEME_FILE_MAX (16u * 1024u * 1024u)
#define PETHEME_NAME_MAX 48u
#define PETHEME_DESC_MAX 96u
#define PETHEME_FILE_NAME_MAX 64u
#define PETHEME_SKIN_FILES_MAX 96u
#define PETHEME_SKIN_TOTAL_MAX (48u * 1024u * 1024u)
#define PETHEME_SKIN_RECIPE_MAX (64u * 1024u)   /* skin/skin.cfg */
#define PETHEME_SKIN_RECIPE "skin.cfg"

typedef struct {
    char key[24];
    uint8_t rgba[4];
} petheme_color_t;

/* A file of the skin: its name without "skin/". */
typedef struct {
    char name[PETHEME_FILE_NAME_MAX];
    const uint8_t *data;
    size_t len;
} petheme_file_t;

typedef struct {
    char name[PETHEME_NAME_MAX];
    char author[PETHEME_NAME_MAX];
    char description[PETHEME_DESC_MAX];   /* a line under its name in Settings ("" none) */
    char version[16];
    char min_peos[16];
    int mode;                  /* 0 day, 1 night, -1 not said */
    uint32_t ncolors;
    petheme_color_t colors[PETHEME_COLORS_MAX];
    /* color-d., color-n.: the theme's own palette by day [0] and by night [1] */
    uint32_t nmode_colors[2];
    petheme_color_t mode_colors[2][PETHEME_COLORS_MAX];
    char font[PETHEME_FILE_NAME_MAX];   /* a font's file name, or "" */
    int animations;            /* 0, 1, or -1 */
    int animation_speed;       /* 10..100, or -1 */
    int cursor_image;          /* 0 soft, 1 image, -1 */
    char background_name[PETHEME_FILE_NAME_MAX];
    const uint8_t *background; /* points into the tar (read) or the caller's bytes (write) */
    size_t background_len;
    char background_n_name[PETHEME_FILE_NAME_MAX];   /* background-n=, or "" */
    const uint8_t *background_n;
    size_t background_n_len;
    char cursor_name[PETHEME_FILE_NAME_MAX];
    const uint8_t *cursor;
    size_t cursor_len;
    int skin;                  /* 1: the theme has its own skin (skin=yes) */
    uint32_t nskin;
    petheme_file_t skin_files[PETHEME_SKIN_FILES_MAX];   /* skin.cfg among them */
} petheme_t;

void petheme_init(petheme_t *t);
/* Adds or replaces a colour; 0, or -1 when full or the key is bad. */
int petheme_set_color(petheme_t *t, const char *key, const uint8_t rgba[4]);
const petheme_color_t *petheme_color(const petheme_t *t, const char *key);
/* The same for the theme's palette by day (night 0, color-d.) or by night
 * (night 1, color-n.). */
int petheme_set_mode_color(petheme_t *t, int night, const char *key, const uint8_t rgba[4]);
const petheme_color_t *petheme_mode_color(const petheme_t *t, int night, const char *key);
/* Adds a file of the skin (the bytes stay the caller's) and sets t->skin;
 * 0, or -1 for a bad name or kind, a second file of that name, too many. */
int petheme_add_skin_file(petheme_t *t, const char *name, const uint8_t *data, size_t len);
const petheme_file_t *petheme_skin_file(const petheme_t *t, const char *name);
/* A name a skin file may have: plain, and .cfg (skin.cfg only), .png, .svg,
 * .ttf, .otf or .txt. */
int petheme_skin_name_ok(const char *name);

/* The archive's size (written only if cap is enough: call with cap 0 to
 * know it). */
size_t petheme_write(const petheme_t *t, uint8_t *out, size_t cap);
/* theme.ini's text for t (the one petheme_write puts in the archive), NUL
 * ended; its length, or 0 when it does not fit in cap. A theme kept as a
 * folder of plain files has it (Theme Editor, docs/skin-colors-plan.md, phase 19). */
size_t petheme_ini(const petheme_t *t, char *ini, size_t cap);

enum {
    PETHEME_OK = 0,
    PETHEME_ERR_FORMAT = -1,   /* not a tar, a bad header */
    PETHEME_ERR_NO_INI = -2,   /* no theme.ini */
    PETHEME_ERR_UNSAFE = -3,   /* a name with a folder or "..", too big */
    PETHEME_ERR_VALUE = -4,    /* a value out of range */
    PETHEME_ERR_MISSING = -5,  /* theme.ini names a file that is not there,
                                  or skin=yes without skin/skin.cfg */
};
/* Reads a .petheme; *t points into tar for the files. */
int petheme_read(petheme_t *t, const uint8_t *tar, size_t len);
/* Reads theme.ini's text into t (already petheme_init'ed), as petheme_read
 * does: the same checks, no files (their names only). */
int petheme_read_ini(petheme_t *t, const char *ini, size_t len);

/* A name fit for a file: letters, digits, space, - _ . kept, others "_". */
void petheme_file_name(const char *theme_name, char *out, size_t cap);
#ifdef __cplusplus
}
#endif
