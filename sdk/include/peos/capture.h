#pragma once
// Screen capture through Starlight (docs/media-plan.md, phase 6, step 2 b;
// SLUI SDK 1.0.34). The shared memory Starlight hands an app that holds the
// "screen.capture" capability: the list of what can be shared, with
// thumbnails ("HOST CAPTURE_LIST"), and the frames of one source ("HOST
// CAPTURE_START"). The SLUI SDK reads them (peos/starlight_ui.h,
// slui_capture_*); the layouts are here for whoever reads them directly.
#include <stdint.h>

#define PEOS_CAPTURE_KIND_SCREEN 0u   // the whole screen, as composed (no pointer)
#define PEOS_CAPTURE_KIND_WINDOW 1u   // one window's inside: title bar and body

// A source's flags (peos_caplist_entry_t.flags).
#define PEOS_CAPTURE_MINIMIZED 1u     // the window is in the dock: no new frames until it shows
#define PEOS_CAPTURE_NO_THUMB 2u      // nothing to show yet (thumb_w/thumb_h are 0)

// The source id of the whole screen; a window's is a serial Starlight gives
// it when it opens (never 0 nor reused while Starlight runs).
#define PEOS_CAPTURE_SOURCE_SCREEN 0u

#define PEOS_CAPTURE_FORMAT_XRGB8888 1u   // 0x00RRGGBB, as the SLUI pixels

// ---------------------------------------------------------------- the list
// The region of "HOST CAPTURE_LIST tw th": this header, the entries, then
// one cell of cell_w x cell_h pixels per entry (XRGB8888, rows cell_w * 4
// bytes apart) holding its thumbnail, scaled to fit keeping the aspect, at
// the cell's top left (thumb_w x thumb_h; the rest of the cell is black).
#define PEOS_CAPLIST_MAGIC 0x54534C43u   // "CLST"
#define PEOS_CAPLIST_VERSION 1u
#define PEOS_CAPLIST_MAX 33u             // the screen and up to 32 windows
#define PEOS_CAPLIST_THUMB_MAX 512u      // tw and th are clamped to this

typedef struct {
    uint32_t kind;            // PEOS_CAPTURE_KIND_*
    uint32_t source;          // what CAPTURE_START takes
    uint32_t width, height;   // the source's full size, in pixels
    uint32_t flags;           // PEOS_CAPTURE_MINIMIZED, PEOS_CAPTURE_NO_THUMB
    uint32_t thumb_w, thumb_h;
    uint32_t thumb_offset;    // bytes from the start of the region to the cell
    uint32_t thumb_pitch;     // cell_w * 4
    uint32_t reserved;
} peos_caplist_entry_t;

typedef struct {
    uint32_t magic;           // PEOS_CAPLIST_MAGIC
    uint32_t version;
    uint32_t count;           // entries; entry 0 is always the screen
    uint32_t cell_w, cell_h;
    uint32_t entry_size;      // sizeof(peos_caplist_entry_t)
    uint32_t format;          // PEOS_CAPTURE_FORMAT_XRGB8888
    uint32_t reserved;
    peos_caplist_entry_t entries[PEOS_CAPLIST_MAX];
} peos_caplist_shm_t;

// ---------------------------------------------------------------- the frames
// The region of "HOST CAPTURE_START": this header (PEOS_CAPTURE_SHM_HEADER_BYTES),
// then PEOS_CAPTURE_SHM_SLOTS slots of slot_size bytes, each one frame of up
// to width x height pixels (XRGB8888, pitch bytes a row). Frame number seq
// goes in slot seq % PEOS_CAPTURE_SHM_SLOTS; Starlight writes the slot's
// info, then ready_slot, then ready_seq last.
//
// Backpressure: the app writes in consumer_seq the frame it reads (and it
// reads nothing older). Starlight writes frame n only while
// consumer_seq + 1 >= n - 1, so the slot being read is never overwritten;
// otherwise it sets waiting = 1 and waits for "HOST CAPTURE_ACK" (the SDK
// sends it when it moves consumer_seq and sees waiting).
#define PEOS_CAPTURE_SHM_MAGIC 0x46504143u   // "CAPF"
#define PEOS_CAPTURE_SHM_VERSION 1u
#define PEOS_CAPTURE_SHM_SLOTS 3u
#define PEOS_CAPTURE_SHM_HEADER_BYTES 4096u

typedef struct {
    volatile uint32_t seq;          // the frame in it (0: none yet)
    volatile uint32_t width;        // the image, at the slot's top left (<= the header's)
    volatile uint32_t height;
    // What changed since frame seq - 1, in this image's pixels (all of it
    // for the first frame and after a change of size). An app that missed
    // frames takes all of it.
    volatile uint32_t dmg_x, dmg_y, dmg_w, dmg_h;
    volatile uint32_t reserved;
    volatile uint64_t time_ns;      // when Starlight copied it (peos_time_ns)
} peos_capture_slot_t;

typedef struct {
    volatile uint32_t magic;        // PEOS_CAPTURE_SHM_MAGIC
    volatile uint32_t version;
    volatile uint32_t slot_count;   // PEOS_CAPTURE_SHM_SLOTS
    volatile uint32_t slot_size;    // bytes
    volatile uint32_t width;        // the largest image a slot holds
    volatile uint32_t height;
    volatile uint32_t pitch;        // bytes a row
    volatile uint32_t format;       // PEOS_CAPTURE_FORMAT_XRGB8888
    volatile uint32_t source;       // the source id
    volatile uint32_t kind;         // PEOS_CAPTURE_KIND_*
    volatile uint32_t ready_seq;    // the newest frame (0: none yet), written last
    volatile uint32_t ready_slot;
    volatile uint32_t consumer_seq; // written by the app: the frame it reads
    volatile uint32_t waiting;      // Starlight holds a frame back: CAPTURE_ACK wanted
    volatile uint32_t ended;        // the source went (CAPTURE_END sent)
    volatile uint32_t reserved0;
    peos_capture_slot_t slots[PEOS_CAPTURE_SHM_SLOTS];
} peos_capture_shm_t;
