#pragma once
/* PeOS's web view (docs/webkit-port-plan.md, phase 5): web pages for a
 * native app. The app (Pegasus, or any app that shows a page) owns its
 * Starlight window; the pages are drawn by another process, webview
 * (/system/webkit/webview: WebKit's UIProcess, a port), which it starts and
 * speaks with on a channel. The app shows the pages' pixels in its window
 * and forwards to the page shown the window's events that fall on it.
 *
 * One webview serves the app's pages (its tabs), each a number the app
 * chooses (1, 2, ...). For each page webview makes a shared memory of its
 * size (PEOS_WV_SURFACE, the descriptor attached), draws the page in it and
 * says what changed (PEOS_WV_DAMAGE); the app copies those parts into its
 * window's pixels. What happens on the page (its address, title, loading,
 * the pointer's shape, a copy, a download...) comes as messages too.
 *
 * libpeos's client (peos_webview_*) starts webview, sends the messages and
 * maps the pages' memory; an app waits on peos_webview_fd beside
 * Starlight's events and reads with peos_webview_next. */
#include <stddef.h>
#include <stdint.h>

#include "peos/abi_versions.h"
#include "peos/event_abi.h"
#include "peos/starlight_ui.h"

#ifdef __cplusplus
extern "C" {
#endif

/* The program, and the descriptor its channel is (an environment variable
 * says which: PEOS_WEBVIEW_FD). */
#define PEOS_WEBVIEW_PROGRAM "/system/webkit/webview"
#define PEOS_WEBVIEW_FD_ENV  "PEOS_WEBVIEW_FD"

/* A message: what, for which page, six numbers, then a text (an address,
 * a title, the clipboard's) of text_len bytes, not NUL-terminated. */
#define PEOS_WV_TEXT_MAX (PEOS_CHANNEL_MSG_MAX - 40u)
typedef struct {
    uint32_t type;      /* PEOS_WV_* */
    uint32_t view;      /* the page: the app's number for it; 0 none */
    int32_t v[6];
    uint32_t text_len;
    uint32_t reserved;  /* 0 */
} peos_webview_msg_t;

/* ---- the app to webview ---- */
#define PEOS_WV_HELLO       1u   /* v0: PEOS_WEBVIEW_ABI */
#define PEOS_WV_NEW         2u   /* a page: v0 x v1 its size */
#define PEOS_WV_CLOSE       3u   /* the page is gone */
#define PEOS_WV_INPUT       4u   /* the page shown: the keys and the pointer go to it */
#define PEOS_WV_RESIZE      5u   /* the page's size: v0 x v1 */
#define PEOS_WV_LOAD        6u   /* text: the address to open */
#define PEOS_WV_NAV         7u   /* v0: PEOS_WV_NAV_* */
#define PEOS_WV_EVENT       8u   /* a window's event for the page: v0 its type
                                    (SLUI_EVENT_*), v1 id, v2 value, v3 value2
                                    (the pointer: the page's coordinates),
                                    v4 keycode | mods << 16, v5 wheel; text */
#define PEOS_WV_FIND        9u   /* text: what to find; v0 PEOS_WV_FIND_* */
#define PEOS_WV_ZOOM       10u   /* v0: the zoom in percent (100: none) */
#define PEOS_WV_PDF        11u   /* text: the file to save the page in as PDF */
#define PEOS_WV_PERMISSION 12u   /* v0 the request (PEOS_WV_ASK), v1 1 allowed, 0 refused;
                                    PEOS_WV_ASK_SCREEN allowed: v2 the shared memory with
                                    the pictures (peos_wv_screen_t), text its name */
#define PEOS_WV_SET        13u   /* v0 PEOS_WV_SET_*, text the value */
#define PEOS_WV_FORGET     14u   /* the sites' data (cookies, storage, cache): text an origin, "" all */
#define PEOS_WV_EDIT       15u   /* v0 PEOS_WV_EDIT_*: the page's editor does it (cut, copy,
                                    paste, undo and redo: PEOS_WV_EVENT, SLUI_EVENT_CLIPCMD) */
#define PEOS_WV_SAVE_IMAGE 16u   /* the image of the page's last PEOS_WV_MENU into the file
                                    text (over it, if it is there; with no extension, the
                                    image's kind is added); told as a download */
#define PEOS_WV_PASTE_IMAGE 17u  /* the clipboard's picture, for the paste that asked
                                    (PEOS_WV_PASTE): a PNG of v0 bytes in the memory
                                    attached (peos_webview_paste_image) */

#define PEOS_WV_STOP_CAPTURE 18u /* v0 PEOS_WV_CAPTURE_*: the page's tracks of those end */

#define PEOS_WV_NAV_BACK    1
#define PEOS_WV_NAV_FORWARD 2
#define PEOS_WV_NAV_RELOAD  3
#define PEOS_WV_NAV_STOP    4

#define PEOS_WV_FIND_NEXT     0x1
#define PEOS_WV_FIND_PREVIOUS 0x2
#define PEOS_WV_FIND_CASE     0x4
#define PEOS_WV_FIND_CLOSE    0x8

#define PEOS_WV_EDIT_DELETE     1   /* the text chosen, in a field */
#define PEOS_WV_EDIT_SELECT_ALL 2

#define PEOS_WV_SET_USER_AGENT 1   /* the page's user agent ("": WebKit's) */
#define PEOS_WV_SET_CONSOLE    2   /* "1": the page's console messages into the app's log */

/* ---- webview to the app ---- */
#define PEOS_WV_READY     101u   /* v0: webview's PEOS_WEBVIEW_ABI */
#define PEOS_WV_SURFACE   102u   /* the page's memory (attached): v0 x v1, v2 bytes a row */
#define PEOS_WV_DAMAGE    103u   /* the page drawn there: v0, v1, v2 x v3 */
#define PEOS_WV_URI       104u   /* text: the page's address */
#define PEOS_WV_TITLE     105u   /* text: its title */
#define PEOS_WV_STATE     106u   /* v0 PEOS_WV_STATE_*, v1 loaded 0..1000 */
#define PEOS_WV_CURSOR    107u   /* v0: the pointer's shape (slui_cursor_t) */
#define PEOS_WV_COPY      108u   /* text: copied, for the clipboard */
#define PEOS_WV_PASTE     109u   /* v0 0: a paste: what the clipboard holds is wanted (a
                                    text: PEOS_WV_EVENT SLUI_EVENT_CLIPBOARD; a picture:
                                    PEOS_WV_PASTE_IMAGE, or nothing). v0 1: the picture
                                    given went nowhere, only text goes there (Starlight
                                    says it when the app calls slui_clipboard_request) */
#define PEOS_WV_OPEN      110u   /* text: an address the page opens in a new one */
#define PEOS_WV_ASK       111u   /* a permission: v0 the request, v1 PEOS_WV_ASK_*, text the site */
#define PEOS_WV_DOWNLOAD  112u   /* v0 the download, v1 PEOS_WV_DL_*, v2 KiB received,
                                    v3 KiB in all (0: not known); text: its file */
#define PEOS_WV_FOUND     113u   /* v0: the matches of PEOS_WV_FIND */
#define PEOS_WV_PDF_DONE  114u   /* v0: 1 saved */
#define PEOS_WV_GONE      115u   /* the page's process ended: v0 why */
#define PEOS_WV_FAILED    116u   /* text: why the page did not load */
#define PEOS_WV_LINK      117u   /* text: the link under the pointer ("" none) */
#define PEOS_WV_NOTIFY    118u   /* a site's notification: text "origin\ntitle\nbody" */

#define PEOS_WV_MENU      119u   /* the right button (the page did not keep it for a menu
                                    of its own): v0, v1 where, v2 PEOS_WV_MENU_*, what is
                                    there; text "link\nimage\ntext chosen" ("" none; an
                                    address too long to tell: "", its flag set) */

#define PEOS_WV_CAPTURE   120u   /* v0 PEOS_WV_CAPTURE_*: what the page holds now */

#define PEOS_WV_CAPTURE_MICROPHONE 0x1
#define PEOS_WV_CAPTURE_CAMERA     0x2
#define PEOS_WV_CAPTURE_SCREEN     0x4

#define PEOS_WV_MENU_LINK      0x01
#define PEOS_WV_MENU_IMAGE     0x02
#define PEOS_WV_MENU_SELECTION 0x04   /* on the text chosen */
#define PEOS_WV_MENU_FIELD     0x08   /* in a field, and what its editor can do now: */
#define PEOS_WV_MENU_CAN_UNDO  0x10
#define PEOS_WV_MENU_CAN_REDO  0x20
#define PEOS_WV_MENU_CAN_CUT   0x40   /* cut, delete */
#define PEOS_WV_MENU_CAN_COPY  0x80
#define PEOS_WV_MENU_CAN_PASTE 0x100
#define PEOS_WV_MENU_PASTE_IMAGE 0x200   /* a picture too (the page may still refuse it) */

#define PEOS_WV_STATE_LOADING     0x1
#define PEOS_WV_STATE_CAN_BACK    0x2
#define PEOS_WV_STATE_CAN_FORWARD 0x4
#define PEOS_WV_STATE_SECURE      0x8

#define PEOS_WV_ASK_NOTIFICATIONS 1
#define PEOS_WV_ASK_MICROPHONE    2
#define PEOS_WV_ASK_CAMERA        3
#define PEOS_WV_ASK_LOCATION      4
#define PEOS_WV_ASK_SCREEN        5
/* PEOS_WV_ASK: v0 the question's number (PEOS_WV_PERMISSION answers it),
 * v1 PEOS_WV_ASK_*, v2 1 when the camera is asked with the microphone;
 * text the site's origin */

#define PEOS_WV_DL_STARTED  1
#define PEOS_WV_DL_PROGRESS 2
#define PEOS_WV_DL_DONE     3
#define PEOS_WV_DL_FAILED   4

/* ---- the screen a page shares ---- */
/* The pictures of what the user chose (PEOS_WV_ASK_SCREEN), from the app to
 * the page's process: a shared memory of the app's (peos_shm_create, allowed
 * to peos_webview_pid), this header in its first PEOS_WV_SCREEN_HEADER bytes,
 * then the slots. The app writes a picture in a slot that is neither `ready`
 * nor `reading`, then sets ready; the page's process sets reading to the
 * ready slot, looks that it is still the ready one, reads it, sets it to 0.
 * One reader takes a picture at a time (the readers of a page share it). */
#define PEOS_WV_SCREEN_MAGIC  0x52435357u   /* "WSCR" */
#define PEOS_WV_SCREEN_HEADER 4096u
#define PEOS_WV_SCREEN_SLOTS  3u
typedef struct {
    uint32_t magic;               /* PEOS_WV_SCREEN_MAGIC */
    uint32_t slot_size;           /* bytes */
    volatile uint32_t ready;      /* the newest picture's slot + 1 (0: none yet) */
    volatile uint32_t reading;    /* the slot being read + 1 (0: none) */
    volatile uint32_t ended;      /* no more pictures come */
    uint32_t reserved[3];
    struct {
        volatile uint32_t seq;    /* the picture's number, from 1 */
        volatile uint32_t width, height;
        volatile uint32_t stride; /* bytes a row; 0x00RRGGBB a pixel, the top byte not defined */
    } slot[PEOS_WV_SCREEN_SLOTS];
} peos_wv_screen_t;

/* ---- the client (libpeos) ---- */
typedef struct peos_webview peos_webview_t;

/* webview started, the hello said: NULL when it cannot be (no program, no
 * capability: the app needs "process", and the pages' processes "jit",
 * "shm" and "network", which webview gets from the app). data_dir: where
 * the pages' data go (cookies, storage, cache: the app's own folder, which
 * its paths allow), NULL: /tmp/webview. */
peos_webview_t *peos_webview_open(const char *data_dir);
void peos_webview_free(peos_webview_t *wv);
/* To wait on (PEOS_WAIT_READ) beside Starlight's events. */
int64_t peos_webview_fd(const peos_webview_t *wv);
/* webview's process, whose children the pages' processes are (peos_shm_allow). */
int64_t peos_webview_pid(const peos_webview_t *wv);
/* The next message, without waiting: 1 with *out (and text, NUL-terminated,
 * at most cap bytes with the NUL), 0 none now, -1 webview is gone. A page's
 * memory (PEOS_WV_SURFACE) is mapped before it is told. */
int peos_webview_next(peos_webview_t *wv, peos_webview_msg_t *out, char *text, size_t cap);
/* A page's pixels (ARGB8888 as SLUI's, *stride bytes a row), NULL until
 * webview made them. */
const uint32_t *peos_webview_pixels(peos_webview_t *wv, uint32_t view, uint32_t *w, uint32_t *h, uint32_t *stride);

/* The messages to webview: 0 sent, -1 not (webview gone). */
int peos_webview_send(peos_webview_t *wv, uint32_t type, uint32_t view, const int32_t v[6], const char *text, size_t len);
int peos_webview_new(peos_webview_t *wv, uint32_t view, uint32_t w, uint32_t h);
int peos_webview_close(peos_webview_t *wv, uint32_t view);
int peos_webview_input(peos_webview_t *wv, uint32_t view);
int peos_webview_resize(peos_webview_t *wv, uint32_t view, uint32_t w, uint32_t h);
int peos_webview_load(peos_webview_t *wv, uint32_t view, const char *uri);
int peos_webview_nav(peos_webview_t *wv, uint32_t view, int op);
/* The clipboard's picture for the page that asked to paste: a PNG, len
 * bytes (peos_png_encode_argb makes one). */
int peos_webview_paste_image(peos_webview_t *wv, uint32_t view, const uint8_t *png, size_t len);
/* A window's event for the page; a pointer's place made the page's: x, y
 * are where the page starts in the window's body. */
int peos_webview_event(peos_webview_t *wv, uint32_t view, const slui_event_t *ev, int32_t x, int32_t y);

#ifdef __cplusplus
}
#endif
