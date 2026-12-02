#pragma once
// The mouse gestures' recognizer (docs/gesture-plan.md, phase 2): free
// shapes. A trace drawn with Caps held is compared with the gestures'
// shapes (models: the starting ones, and those the user records in
// Settings by drawing them three times); the most alike wins when it is
// alike enough. Pure: no drawing, no state, no allocation; Starlight calls
// it once, when Caps is let go, and Settings when a gesture is recorded.
//
// How: the trace is cut into PEOS_GESTURE_POINTS points the same distance
// apart along it, centred and scaled to a fixed size keeping its
// proportions (a line stays a line). Two shapes are compared as
// "Protractor" does (Li, 2010; the $1 recognizer's family): how alike the
// two point lists are, the trace turned by the best angle up to
// PEOS_GESTURE_TURN_MAX degrees (a hand is off by a few degrees; "<-" and
// "->", or a stroke down then right and right then down, stay apart). The
// way it was drawn counts, except for a closed shape (a circle, a
// triangle): that one is the same from any start, either way round.
#include <stddef.h>
#include <stdint.h>

#define PEOS_GESTURE_POINTS 32
#define PEOS_GESTURE_TURN_MAX 25        // degrees
#define PEOS_GESTURE_ALIKE_MIN 900      // of 1000: less is no gesture

// A shape: its points, centred on 0 and fitting -1000..1000 (the larger
// side), in the order drawn.
typedef struct {
    int16_t xy[2 * PEOS_GESTURE_POINTS];
    uint8_t loop;   // closed: ending near where it started (any start, either way)
} peos_gesture_shape_t;

// The trace's npoints points (x, y pairs: xy[2 * i], xy[2 * i + 1]), in the
// order drawn, as a shape: 1, or 0 (out cleared) when it is too short to be
// a gesture (a click that moved).
int peos_gesture_shape(const int32_t *xy, size_t npoints, peos_gesture_shape_t *out);

// How alike a trace's shape is to a gesture's: 0 to 1000 (1000 the same).
// A closed gesture takes the trace from any of its points, either way.
uint32_t peos_gesture_alike(const peos_gesture_shape_t *trace, const peos_gesture_shape_t *gesture);

// The gesture among n that the trace is: its index, or -1 when none is
// PEOS_GESTURE_ALIKE_MIN alike. *alike (may be NULL): the best one's.
int peos_gesture_match(const peos_gesture_shape_t *trace, const peos_gesture_shape_t *gestures, size_t n,
                       uint32_t *alike);

// The starting gestures (docs/gesture-plan.md, question 3): left, right,
// down, up, down then right, a circle. 1, or 0 for no such one.
enum {
    PEOS_GESTURE_LEFT = 0,
    PEOS_GESTURE_RIGHT,
    PEOS_GESTURE_DOWN,
    PEOS_GESTURE_UP,
    PEOS_GESTURE_DOWN_RIGHT,
    PEOS_GESTURE_CIRCLE,
    PEOS_GESTURE_STARTING,   // how many
};
int peos_gesture_starting(int which, peos_gesture_shape_t *out);

// A shape as text, as /starlight/config/gestures.cfg keeps it: "~" first
// when closed, then the points' x,y one space apart ("~ 0,-1000 195,-981
// ..."). The length written (0 when it does not fit cap, NUL included);
// PEOS_GESTURE_TEXT_MAX always fits.
#define PEOS_GESTURE_TEXT_MAX (2 + PEOS_GESTURE_POINTS * 12 + 1)
size_t peos_gesture_format(const peos_gesture_shape_t *g, char *buf, size_t cap);

// The text back: 1 when it is a shape (PEOS_GESTURE_POINTS points, each in
// -1000..1000).
int peos_gesture_parse(const char *s, peos_gesture_shape_t *out);
