#pragma once
// The mouse gestures' recognizer (docs/gesture-plan.md, phase 2): the
// points of a trace drawn with Caps held, read as up to 8 strokes in 8
// directions ("D R": down, then right), or as a circle. Pure: no drawing,
// no state, no allocation; Starlight calls it once, when Caps is let go,
// and Settings when a gesture is recorded (the same trace three times).
#include <stddef.h>
#include <stdint.h>

// The 8 directions, clockwise from the right, with y growing downwards
// (the screen's): right, down-right, down, down-left, left, up-left, up,
// up-right.
enum {
    PEOS_GESTURE_R = 0,
    PEOS_GESTURE_DR,
    PEOS_GESTURE_D,
    PEOS_GESTURE_DL,
    PEOS_GESTURE_L,
    PEOS_GESTURE_UL,
    PEOS_GESTURE_U,
    PEOS_GESTURE_UR,
};

#define PEOS_GESTURE_STROKES_MAX 8

typedef struct {
    uint8_t n;                                   // strokes (0: a circle, or nothing)
    uint8_t dirs[PEOS_GESTURE_STROKES_MAX];      // PEOS_GESTURE_*
    int8_t circle;                               // 1 clockwise, -1 the other way, 0 not a circle
} peos_gesture_t;

// The trace's npoints points (x, y pairs: xy[2 * i], xy[2 * i + 1]), in the
// order drawn. 1 and *out set when it reads as a gesture: a circle, or 1 to
// 8 strokes that make up most of the trace; 0 (out cleared) when it is too
// short or a scribble that is neither.
int peos_gesture_read(const int32_t *xy, size_t npoints, peos_gesture_t *out);

// The same gesture (a circle is one either way round).
int peos_gesture_same(const peos_gesture_t *a, const peos_gesture_t *b);

// Its text, as /starlight/config/gestures.cfg keeps it: the strokes by
// their names ("R", "DR", "D", ...) one space apart ("D R"), or "O" for a
// circle. The length written (0 when it does not fit cap, NUL included).
size_t peos_gesture_format(const peos_gesture_t *g, char *buf, size_t cap);

// The text back: 1 when it names a gesture (the same tokens, any spacing).
int peos_gesture_parse(const char *s, peos_gesture_t *out);
