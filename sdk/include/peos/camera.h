/* The cameras (docs/media-plan.md, phase 6, step 3; questions 14 and 16,
 * decided 2026-12-01): USB Video Class cameras (kernel/usb/uvc.c: on xHCI,
 * the home PC's Logitech StreamCam; behind the Apple T2, the MacBook's
 * FaceTime HD) and the pretend one of the tests (camfake=1).
 *
 * peos_camera_list tells which cameras there are and what they give: their
 * formats, each a fourcc (PEOS_CAMERA_FOURCC_*), a size and frame intervals.
 * It needs no right. A program with the "camera" capability opens one with
 * a format (peos_camera_open): a descriptor, one opener at a time per
 * camera. The camera streams only while it is open: the first open sets it
 * going (its light comes on), the close stops it (the light goes off).
 *
 * The frames come as the camera sends them, never converted: MJPEG bytes
 * (a whole JPEG, SOI to EOI; the program decodes it: peos_camera_jpeg in
 * libpeos is not there yet, Pegasus has its own decoder) or YUY2 pixels
 * (width * 2 bytes a row, no padding). They are written into a region the
 * program maps (peos_camera_map): a header and PEOS_CAMERA_SHM_SLOTS slots,
 * each holding one whole frame. The descriptor is ready (PEOS_WAIT_READ)
 * when a frame newer than the one the program took is there, or at the end
 * (the camera unplugged, or it could not start): peos_camera_shm_t.ended.
 *
 * Taking a frame (peos_camera_take does it):
 *   n = ready_seq; s = ready_slot;          (n == consumer_seq: none new)
 *   consumer_seq = n; full fence;
 *   slots[s].seq == n ? read it : start again.
 * The kernel never writes into the slot of consumer_seq, nor the one of
 * ready_seq: a slow program misses frames (counted in dropped), it never
 * sees one being written, and the camera never waits for it. The program
 * reads only; consumer_seq is the one word it writes. */
#pragma once
#include <stdint.h>

#define PEOS_CAMERA_FOURCC(a, b, c, d) \
    ((uint32_t)(a) | ((uint32_t)(b) << 8) | ((uint32_t)(c) << 16) | ((uint32_t)(d) << 24))
#define PEOS_CAMERA_FOURCC_MJPG PEOS_CAMERA_FOURCC('M', 'J', 'P', 'G')   /* Motion JPEG: one JPEG a frame */
#define PEOS_CAMERA_FOURCC_YUY2 PEOS_CAMERA_FOURCC('Y', 'U', 'Y', '2')   /* 4:2:2, Y0 U Y1 V */
#define PEOS_CAMERA_FOURCC_NV12 PEOS_CAMERA_FOURCC('N', 'V', '1', '2')   /* 4:2:0: the Y plane, then UV */

#define PEOS_CAMERA_MAX 8u            /* cameras listed at most */
#define PEOS_CAMERA_FORMATS_MAX 48u   /* formats (fourcc and size) of one camera at most */
#define PEOS_CAMERA_INTERVALS_MAX 8u  /* discrete frame intervals of one format at most */

/* Frame intervals are in 100 ns units, as UVC has them: 333333 is 30 fps. */
#define PEOS_CAMERA_INTERVAL_FPS(fps) ((fps) ? 10000000u / (fps) : 0u)

typedef struct {
    uint32_t fourcc;          /* PEOS_CAMERA_FOURCC_* */
    uint16_t width, height;
    uint32_t max_frame_bytes; /* the most one frame of it may take */
    uint32_t interval_default;
    /* Discrete intervals (interval_count of them, shortest first), or, with
     * interval_count 0, every interval from interval_min to interval_max in
     * steps of interval_step. */
    uint32_t interval_count;
    uint32_t intervals[PEOS_CAMERA_INTERVALS_MAX];
    uint32_t interval_min, interval_max, interval_step;
    uint32_t reserved;
} peos_camera_format_t;

/* peos_camera_info_t.flags */
#define PEOS_CAMERA_USB 1u        /* a USB Video Class camera (on xHCI or behind the T2) */
#define PEOS_CAMERA_FAKE 2u       /* the pretend one (camfake=1, the tests) */
#define PEOS_CAMERA_OPEN 4u       /* someone has it open: a new open is refused (busy) */
#define PEOS_CAMERA_STREAMING 8u  /* it is sending frames now (its light is on) */
#define PEOS_CAMERA_T2 16u        /* behind the Apple T2 (the MacBook's FaceTime HD) */

typedef struct {
    uint32_t id;              /* never reused while PeOS runs (a camera put back gets a new one) */
    uint32_t flags;           /* PEOS_CAMERA_* */
    uint16_t vendor, product; /* USB ids; 0 for the pretend one */
    uint32_t format_count;
    uint64_t frames;          /* whole frames it gave since the boot */
    uint64_t dropped;         /* frames lost since the boot: broken, too big */
    char name[48];            /* "Logitech StreamCam", "PeOS fake camera" */
    peos_camera_format_t formats[PEOS_CAMERA_FORMATS_MAX];
} peos_camera_info_t;

/* peos_camera_open's errors (besides -1: no "camera" right, bad arguments). */
#define PEOS_CAMERA_ERR_BUSY (-2)     /* another descriptor has it open */
#define PEOS_CAMERA_ERR_NONE (-3)     /* no such camera, or it does not give that format */
#define PEOS_CAMERA_ERR_MEMORY (-4)   /* no memory for the frames */

/* ---------------------------------------------------------------- the frames */
#define PEOS_CAMERA_SHM_MAGIC 0x4D414350u   /* "PCAM" */
#define PEOS_CAMERA_SHM_VERSION 1u
#define PEOS_CAMERA_SHM_SLOTS 3u
#define PEOS_CAMERA_SHM_HEADER_BYTES 4096u

/* peos_camera_shm_t.ended */
#define PEOS_CAMERA_END_NONE 0u
#define PEOS_CAMERA_END_GONE 1u       /* the camera went (unplugged) */
#define PEOS_CAMERA_END_TAKEN 3u      /* who opened it took it back (peos_capture_leash) */
#define PEOS_CAMERA_END_FAILED 2u     /* it could not start (the device refused the format, no bandwidth) */

typedef struct {
    volatile uint32_t seq;        /* the frame in it; 0: none, or being written */
    volatile uint32_t bytes;      /* its length */
    volatile uint32_t offset;     /* bytes from the start of the region to its first byte */
    volatile uint32_t reserved;
    volatile uint64_t time_ns;    /* when its last bytes came (the clock of peos_time_ns) */
} peos_camera_slot_t;

typedef struct {
    volatile uint32_t magic;      /* PEOS_CAMERA_SHM_MAGIC */
    volatile uint32_t version;
    volatile uint32_t slot_count; /* PEOS_CAMERA_SHM_SLOTS */
    volatile uint32_t slot_size;  /* bytes a slot holds: the largest frame */
    volatile uint32_t fourcc;     /* the format opened */
    volatile uint32_t width, height;
    volatile uint32_t interval;   /* the frame interval the camera agreed to (100 ns units; 0 until it started) */
    volatile uint32_t ready_seq;  /* the newest whole frame (0: none yet), written last */
    volatile uint32_t ready_slot;
    volatile uint32_t consumer_seq; /* written by the program: the frame it reads */
    volatile uint32_t ended;      /* PEOS_CAMERA_END_*: no frame after this */
    volatile uint32_t dropped;    /* frames lost on this descriptor (broken, too big) */
    volatile uint32_t camera_id;
    volatile uint32_t reserved[2];
    peos_camera_slot_t slots[PEOS_CAMERA_SHM_SLOTS];
} peos_camera_shm_t;
