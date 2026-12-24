/* A screen recording (docs/release-1.0.0-plan.md, phase 17): Starlight and
 * /bin/screenrecd, the process that encodes it (userland/progs/screenrecd.c).
 *
 * Starlight starts one for each recording, with its end of a channel as
 * descriptor 3 and only the rights the recording needs, and sends START with
 * the frames' shared memory: SCREENREC_SLOTS pictures of XRGB8888, one after
 * the other. Then a FRAME each time the region changed (a slot whole, where
 * it differs from the frame before), at most SCREENREC_FPS a second; the
 * process answers FREE when it has read a slot, and Starlight writes only in
 * slots it has back: when the process is behind, Starlight's changes gather
 * until the next free slot, the desktop never waits. STOP, or the channel
 * closed (Starlight gone), ends the file; DONE says how it went and the
 * process exits. A write that fails (a full disk) ends the recording by
 * itself: DONE comes unasked, the file kept as far as it got.
 *
 * Times are peos_time_ns's, the same clock in both. */
#pragma once
#include <stdint.h>

#define SCREENREC_PATH "/bin/screenrecd"
#define SCREENREC_FD 3
#define SCREENREC_MAGIC 0x43455253u   /* "SREC" */
#define SCREENREC_SLOTS 3u
#define SCREENREC_FPS 30u
/* A larger region is recorded smaller, the same shape: VP8 on one CPU does
 * not keep up with more (the measures are in the plan). */
#define SCREENREC_MAX_PIXELS (1920u * 1200u)

enum {
    SCREENREC_START = 1,   /* to the process, with the shared memory's descriptor */
    SCREENREC_FRAME = 2,
    SCREENREC_STOP = 3,
    SCREENREC_FREE = 16,   /* from it */
    SCREENREC_RUNNING = 17,/* the file is open */
    SCREENREC_DONE = 18,
};

#define SCREENREC_SOUND_SYSTEM 1u     /* what the computer plays */
#define SCREENREC_SOUND_MIC 2u

enum { SCREENREC_OK = 0, SCREENREC_ERR_OPEN = 1, SCREENREC_ERR_WRITE = 2 };

typedef struct {
    uint32_t magic, op;
    uint32_t slot;                    /* FRAME, FREE */
    uint32_t result;                  /* DONE: SCREENREC_OK, SCREENREC_ERR_* */
    uint64_t time_ns;                 /* START: the recording's 0; FRAME: when; STOP: the end */
    uint32_t w, h, pitch, slot_size;  /* START: the region, even sizes */
    uint32_t x0, y0, x1, y1;          /* FRAME: where it differs from the frame before */
    uint32_t sound;                   /* START: SCREENREC_SOUND_* */
    uint32_t frames, skipped;         /* DONE */
    uint64_t bytes;                   /* DONE */
    char path[160];                   /* START */
} screenrec_msg_t;
