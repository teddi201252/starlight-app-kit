#pragma once

#include <stdint.h>
#include <stddef.h>

#include "peos/event_abi.h"
#include "peos/gamepad.h"
#include "peos/capture.h"
#include "peos/shortcuts.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    SLUI_EVENT_NONE = 0,
    SLUI_EVENT_BUTTON = 1,
    SLUI_EVENT_SLIDER = 2,
    SLUI_EVENT_HOST_ERROR = 3,
    SLUI_EVENT_TOGGLE = 4,
    SLUI_EVENT_SELECT = 5,
    SLUI_EVENT_TEXT_INPUT = 6,
    SLUI_EVENT_SCROLL_V = 7,
    SLUI_EVENT_TEXT_AREA = 8,
    SLUI_EVENT_KEY_DOWN = 9,
    SLUI_EVENT_KEY_UP = 10,
    SLUI_EVENT_KEY_REPEAT = 11,
    SLUI_EVENT_PANEL_INPUT = 12,
    SLUI_EVENT_DOUBLE_CLICK = 13,
    SLUI_EVENT_CONTEXT_MENU = 14,
    // The body (where the app draws) is value x value2 now: lay out again.
    // It comes once the app has said hello, and on every resize.
    SLUI_EVENT_RESIZE = 15,
    // The user chose another language: text is its code ("it", "en").
    // slui_text and slui_resource already answer in it: draw again. value 1:
    // the shortcuts changed (slui_shortcut), not the language.
    SLUI_EVENT_LANGUAGE = 16,
    // The surface asked with slui_pixels_open is ready: value x value2
    // pixels (0 x 0: Starlight had no room for it).
    SLUI_EVENT_PIXELS = 17,
    // The mouse over the pixels shown with slui_pixels (SLUI SDK 1.0.8, the
    // browser's page): id is what happened (SLUI_POINTER_*), value x value2
    // where, from the top left of that part of the body; keycode the buttons
    // held (bit 0 left, 1 right, 2 middle), mods the modifiers, wheel the
    // notches (up positive). A press there gives the pixels the keyboard
    // (SLUI_EVENT_CHAR) and is followed until it is let go, also outside.
    // A press in a slui_press_zone comes as these too (SLUI SDK 1.0.26).
    SLUI_EVENT_POINTER = 18,
    // A character typed while the pixels have the keyboard (or, in an app
    // without pixels, while no control has it: SLUI SDK 1.0.11): text
    // (UTF-8), value its code point. The keys come as KEY_DOWN as always.
    SLUI_EVENT_CHAR = 19,
    // The clipboard's text (UTF-8), asked with slui_clipboard_request()
    // (SLUI SDK 1.0.9).
    SLUI_EVENT_CLIPBOARD = 20,
    // Caps+A (copy) or Caps+S (paste), PeOS's clipboard keys, while no
    // text field has the keyboard (SLUI SDK 1.0.10; in an app with pixels
    // also before they are clicked since 1.0.45): value
    // SLUI_CLIP_COPY or SLUI_CLIP_PASTE. The app copies its selection with
    // slui_clipboard_copy, or pastes after slui_clipboard_request (or
    // pastes something of its own: Curiosity, a file). Caps+Z and Caps+Y
    // come as SLUI_CLIP_UNDO and SLUI_CLIP_REDO (SLUI SDK 1.0.14).
    SLUI_EVENT_CLIPCMD = 21,
    // A file to open, from another app (slui_open_file_with) or Orbit
    // (SLUI SDK 1.0.12): text is its path. It comes once the app said
    // hello, also when the app was started to open it.
    SLUI_EVENT_OPEN_FILE = 22,
    // One of the app's options in a text field's menu (slui_text_menu,
    // SLUI SDK 1.0.14): id the field, value the option's index.
    SLUI_EVENT_TEXT_MENU = 23,
    // The window is being closed (its close button, Caps+W, Close in the
    // dock) while the app said it has work not saved (slui_close_guard,
    // SLUI SDK 1.0.18): the window stays; the app asks ("Don't save /
    // Cancel / Save") and, to close, ends with peos_exit(0).
    SLUI_EVENT_CLOSE_REQUEST = 24,
    // Where the caret is in a text area that asked for it
    // (SLUI_TA_CARET_EVENTS, SLUI SDK 1.0.19): id the area, value the
    // caret's byte in the text, value2 the other end of the selection
    // (the same as value when nothing is selected). When it moves.
    SLUI_EVENT_TEXT_CARET = 25,
    // Files dragged from another app and let go over this window (SLUI SDK
    // 1.0.21, slui_drag_files): one event per file, text the path, id its
    // place in the group (0 first), keycode how many files the group has,
    // value x value2 where the pointer was let go, from the body's top left.
    SLUI_EVENT_DROP_FILE = 26,
    // A drag starts from one of the rows given to slui_drag_rows (SLUI SDK
    // 1.0.22): id the row's list item, mods the modifiers. The left button
    // is still held: answer with slui_drag_files (the row's files, or the
    // chosen ones). The row's click is cancelled.
    SLUI_EVENT_DRAG_BEGIN = 27,
    // Files dragged over this window (SLUI SDK 1.0.23): id 1 and value x
    // value2 the pointer, from the body's top left, as it moves; id 0 once
    // when they leave (let go, Esc, or elsewhere). Where they would land can
    // light up (design/curiosity/, "Trascinare dentro Curiosity"). Only to an
    // app that takes files and gave slui_drag_rows.
    SLUI_EVENT_DRAG_OVER = 28,
    // The app's window became the active one or stopped being it (SLUI SDK
    // 1.0.29): value 1 active (it gets the keyboard), 0 not; value2 1 when
    // it is minimized in the dock. Once when the window opens, then at each
    // change. A browser's document.hasFocus() and visibilityState.
    SLUI_EVENT_ACTIVE = 29,
    // A game controller (SLUI SDK 1.0.33, docs/gamepad-plan.md phase 5),
    // only to an app that asked with slui_gamepad_listen(1), and only while
    // its window is the active one. id the slot (0..7), value the record's
    // type (PEOS_GAMEPAD_CONNECT, _DISCONNECT, _STATE: peos/gamepad.h);
    // slui_event_gamepad() gives the whole record. When the window becomes
    // active it gets a CONNECT and a STATE for every controller there; when
    // it stops being active, a STATE with everything released for each.
    SLUI_EVENT_GAMEPAD = 30,
    // Screen capture (SLUI SDK 1.0.34, docs/media-plan.md phase 6; the app
    // needs the "screen.capture" capability): see slui_capture_list.
    // The list asked for came: value how many sources (0: none, or refused),
    // value2 SLUI_CAPTURE_OK, _DENIED (no "screen.capture") or _FAILED.
    SLUI_EVENT_CAPTURE_LIST = 31,
    // A new frame of the capture: id the source, value its number (seq);
    // slui_capture_frame() gives it.
    SLUI_EVENT_CAPTURE_FRAME = 32,
    // The capture ended: id the source, value SLUI_CAPTURE_END_* (stopped by
    // the app, the window closed, no such source, no memory, refused).
    SLUI_EVENT_CAPTURE_END = 33,
    // A gesture drawn while the app records them (SLUI SDK 1.0.35,
    // slui_gesture_record): text its shape, as peos/gesture.h's
    // peos_gesture_parse reads it.
    SLUI_EVENT_GESTURE = 34,
    // The window went into full screen (value 1) or out of it (value 0),
    // asked with slui_window_fullscreen or not: another window came in
    // front, it was minimized (SLUI SDK 1.0.36).
    SLUI_EVENT_FULLSCREEN = 35,
    // The theme changed (Settings: day or night, the colours, the shadows;
    // SLUI SDK 1.0.37): slui_theme_query reads it again from now on. Draw
    // again what the app colours by itself.
    SLUI_EVENT_THEME = 36,
    // The screen is value x value2 (in the windows' pixels, after the
    // interface scale; SLUI SDK 1.0.39): when the window opens and when the
    // screen changes (a new mode, another scale). Only its size: what a
    // browser's page asks with screen.width. slui_screen_size reads it too.
    SLUI_EVENT_SCREEN = 37,
    // A picture from the clipboard, asked with slui_clipboard_request_any
    // (SLUI SDK 1.0.45): value x value2 pixels (slui_clipboard_image has
    // them), text its name (a file's, "" for none). 0 x 0: it did not come
    // (no memory, or the app has no "shm" capability).
    SLUI_EVENT_CLIPBOARD_IMAGE = 38,
    // What the clipboard holds changed (slui_clipboard_watch, SLUI SDK
    // 1.0.45): value SLUI_CLIPBOARD_NONE, _TEXT or _IMAGE.
    SLUI_EVENT_CLIPBOARD_KIND = 39,
    // The answer to slui_ask_folder or slui_ask_file (SLUI SDK 1.0.48): text
    // is the path the user gave the app, usable from now on; value the
    // rights (SLUI_GRANT_READ, or SLUI_GRANT_READ_WRITE). Text "" and value
    // 0: nothing was given (Cancel, or it could not be asked).
    SLUI_EVENT_GRANTED = 40,
} slui_event_type_t;

#define SLUI_CLIP_COPY 1u
#define SLUI_CLIP_PASTE 2u
#define SLUI_CLIP_UNDO 3u
#define SLUI_CLIP_REDO 4u
#define SLUI_CLIP_CUT 5u    /* Caps+D (SLUI SDK 1.0.18) */

#define SLUI_POINTER_MOVE 1u
#define SLUI_POINTER_DOWN 2u
#define SLUI_POINTER_UP 3u
#define SLUI_POINTER_WHEEL 4u

#define SLUI_SDK_VERSION_MAJOR 1u
#define SLUI_SDK_VERSION_MINOR 0u
#define SLUI_SDK_VERSION_PATCH 49u
#define SLUI_SDK_VERSION_U32 ((SLUI_SDK_VERSION_MAJOR << 16) | (SLUI_SDK_VERSION_MINOR << 8) | SLUI_SDK_VERSION_PATCH)

#define SLUI_PROTOCOL_VERSION 1u
#define SLUI_PROTOCOL_MIN_SUPPORTED 1u
#define SLUI_PROTOCOL_MAX_SUPPORTED 1u

#define SLUI_CAP_LABEL        (1u << 0)
#define SLUI_CAP_BUTTON       (1u << 1)
#define SLUI_CAP_SLIDER       (1u << 2)
#define SLUI_CAP_EVENT_BUTTON (1u << 3)
#define SLUI_CAP_EVENT_SLIDER (1u << 4)
#define SLUI_CAP_IMAGE_FILE   (1u << 5)
#define SLUI_CAP_TOGGLE       (1u << 6)
#define SLUI_CAP_SELECT       (1u << 7)
#define SLUI_CAP_TEXT_INPUT   (1u << 8)
#define SLUI_CAP_SCROLL_V     (1u << 9)
#define SLUI_CAP_EVENT_TOGGLE     (1u << 10)
#define SLUI_CAP_EVENT_SELECT     (1u << 11)
#define SLUI_CAP_EVENT_TEXT_INPUT (1u << 12)
#define SLUI_CAP_EVENT_SCROLL_V   (1u << 13)
#define SLUI_CAP_CLIP             (1u << 14)
#define SLUI_CAP_SEPARATOR        (1u << 15)
#define SLUI_CAP_LIST_ITEM        (1u << 16)
#define SLUI_CAP_DISABLED_STATE   (1u << 17)
#define SLUI_CAP_RECT             (1u << 18)
#define SLUI_CAP_RECT_ALPHA       (1u << 19)
#define SLUI_CAP_TEXT_AREA        (1u << 20)
#define SLUI_CAP_EVENT_TEXT_AREA  (1u << 21)
#define SLUI_CAP_EVENT_KEYBOARD   (1u << 22)
#define SLUI_CAP_THEME_TOKENS     (1u << 23)
#define SLUI_CAP_GRADIENT_2D      (1u << 24)
#define SLUI_CAP_PANEL_INPUT      (1u << 25)
#define SLUI_CAP_FONT_SIZE        (1u << 26)
#define SLUI_CAP_EVENT_DOUBLE_CLICK (1u << 27)
#define SLUI_CAP_CONTEXT_MENU       (1u << 28)
#define SLUI_CAP_EVENT_CONTEXT_MENU (1u << 29)
#define SLUI_CAP_FOCUS              (1u << 30)
// BUTTONP, SEGMENT and SWATCH: the primary button, the segmented control
// and the colour swatch.
#define SLUI_CAP_SOFT_CONTROLS      (1u << 31)

#define SLUI_MOD_SHIFT (1u << 0)
#define SLUI_MOD_CTRL  (1u << 1)
#define SLUI_MOD_ALT   (1u << 2)
#define SLUI_MOD_SUPER (1u << 3)
// The key is on the numeric keypad (SLUI SDK 1.0.21): keycode 0x48 with it
// is the keypad's 8, without it the arrow up (and so for 0x47..0x53, the
// keypad's * 0x37, / 0x35 and Enter 0x1C). The keypad writes its digits
// (SLUI_EVENT_CHAR, text fields) as the main keys do.
#define SLUI_MOD_KEYPAD (1u << 4)

typedef struct {
    slui_event_type_t type;
    uint32_t id;
    uint32_t value;
    uint32_t value2;
    uint16_t keycode;
    uint16_t mods;
    const char *text;
    uint32_t text_len;
    int32_t wheel;      // SLUI_EVENT_POINTER, SLUI_POINTER_WHEEL
} slui_event_t;

typedef enum {
    SLUI_COLOR_BG_CANVAS = 0,
    SLUI_COLOR_BG_PANEL,
    SLUI_COLOR_BG_CONTROL,
    SLUI_COLOR_BG_CONTROL_HOVER,
    SLUI_COLOR_BG_CONTROL_ACTIVE,
    SLUI_COLOR_BORDER,
    SLUI_COLOR_BORDER_FOCUS,
    SLUI_COLOR_TEXT_PRIMARY,
    SLUI_COLOR_TEXT_SECONDARY,
    SLUI_COLOR_TEXT_DISABLED,
    SLUI_COLOR_ACCENT,
    SLUI_COLOR_ACCENT_HOVER,
    SLUI_COLOR_ACCENT_ACTIVE,
    SLUI_COLOR_DANGER,
    SLUI_COLOR_SUCCESS,
    SLUI_COLOR_WARNING,
    // Soft UI (Starlight's shadows and the neon accent).
    SLUI_COLOR_SHADOW_DARK,
    SLUI_COLOR_SHADOW_LIGHT,
    SLUI_COLOR_NEON,
    // The line around surfaces when the shadows are faint (theme.cfg outline):
    // drawn as strong as the shadows are weak, times its own alpha.
    SLUI_COLOR_OUTLINE,
    SLUI_COLOR_COUNT
} slui_color_token_t;

typedef enum {
    SLUI_STACK_HORIZONTAL = 0,
    SLUI_STACK_VERTICAL = 1,
} slui_stack_axis_t;

typedef struct {
    uint32_t x;
    uint32_t y;
    uint32_t w;
    uint32_t h;
    uint32_t spacing;
    uint32_t cursor;
    slui_stack_axis_t axis;
} slui_stack_t;

typedef struct {
    uint32_t x;
    uint32_t y;
    uint32_t w;
    uint32_t h;
    uint32_t cols;
    uint32_t rows;
    uint32_t gap_x;
    uint32_t gap_y;
    uint32_t cursor;
} slui_grid_t;

// A stack: boxes one after the other in x, y, w, h, down
// (SLUI_STACK_VERTICAL) or across, <spacing> between them. Begin it once a
// frame, then ask slui_stack_next for each box.
static inline void slui_stack_begin(slui_stack_t *stack,
                                    uint32_t x, uint32_t y, uint32_t w, uint32_t h,
                                    slui_stack_axis_t axis, uint32_t spacing) {
    if (!stack) return;
    stack->x = x;
    stack->y = y;
    stack->w = w;
    stack->h = h;
    stack->spacing = spacing;
    stack->cursor = 0u;
    stack->axis = axis;
}

// The next box of the stack, <primary_size> tall (down) or wide (across),
// as wide or as tall as the stack. 0 when it does not fit any more.
static inline int slui_stack_next(slui_stack_t *stack, uint32_t primary_size,
                                  uint32_t *out_x, uint32_t *out_y,
                                  uint32_t *out_w, uint32_t *out_h) {
    if (!stack || !out_x || !out_y || !out_w || !out_h || primary_size == 0u) return 0;

    if (stack->axis == SLUI_STACK_VERTICAL) {
        if (stack->cursor > stack->h) return 0;
        if (primary_size > (stack->h - stack->cursor)) return 0;

        *out_x = stack->x;
        *out_y = stack->y + stack->cursor;
        *out_w = stack->w;
        *out_h = primary_size;
    } else {
        if (stack->cursor > stack->w) return 0;
        if (primary_size > (stack->w - stack->cursor)) return 0;

        *out_x = stack->x + stack->cursor;
        *out_y = stack->y;
        *out_w = primary_size;
        *out_h = stack->h;
    }

    uint32_t next_cursor = stack->cursor + primary_size;
    if (next_cursor < stack->cursor) return 0;
    if (stack->spacing > 0u) {
        if (next_cursor > 0xFFFFFFFFu - stack->spacing) return 0;
        next_cursor += stack->spacing;
    }
    stack->cursor = next_cursor;
    return 1;
}

// A grid: x, y, w, h cut into cols x rows equal cells, gap_x and gap_y
// between them. Begin it once a frame.
static inline void slui_grid_begin(slui_grid_t *grid,
                                   uint32_t x, uint32_t y, uint32_t w, uint32_t h,
                                   uint32_t cols, uint32_t rows,
                                   uint32_t gap_x, uint32_t gap_y) {
    if (!grid) return;
    grid->x = x;
    grid->y = y;
    grid->w = w;
    grid->h = h;
    grid->cols = cols;
    grid->rows = rows;
    grid->gap_x = gap_x;
    grid->gap_y = gap_y;
    grid->cursor = 0u;
}

// The size of one cell of the grid. 0 when the gaps take all the room.
static inline int slui_grid_metrics(const slui_grid_t *grid, uint32_t *cell_w, uint32_t *cell_h) {
    if (!grid || !cell_w || !cell_h || grid->cols == 0u || grid->rows == 0u) return 0;

    uint64_t gaps_x = (uint64_t)(grid->cols - 1u) * (uint64_t)grid->gap_x;
    uint64_t gaps_y = (uint64_t)(grid->rows - 1u) * (uint64_t)grid->gap_y;
    if (gaps_x >= (uint64_t)grid->w || gaps_y >= (uint64_t)grid->h) return 0;

    *cell_w = (uint32_t)(((uint64_t)grid->w - gaps_x) / (uint64_t)grid->cols);
    *cell_h = (uint32_t)(((uint64_t)grid->h - gaps_y) / (uint64_t)grid->rows);
    return (*cell_w > 0u && *cell_h > 0u) ? 1 : 0;
}

// The box of the cell at <col>, <row> (from 0). 0 outside the grid.
static inline int slui_grid_cell(const slui_grid_t *grid, uint32_t col, uint32_t row,
                                 uint32_t *out_x, uint32_t *out_y,
                                 uint32_t *out_w, uint32_t *out_h) {
    if (!grid || !out_x || !out_y || !out_w || !out_h) return 0;
    if (col >= grid->cols || row >= grid->rows) return 0;

    uint32_t cell_w = 0u;
    uint32_t cell_h = 0u;
    if (!slui_grid_metrics(grid, &cell_w, &cell_h)) return 0;

    uint64_t step_x = (uint64_t)cell_w + (uint64_t)grid->gap_x;
    uint64_t step_y = (uint64_t)cell_h + (uint64_t)grid->gap_y;
    uint64_t px = (uint64_t)grid->x + ((uint64_t)col * step_x);
    uint64_t py = (uint64_t)grid->y + ((uint64_t)row * step_y);
    if (px > 0xFFFFFFFFu || py > 0xFFFFFFFFu) return 0;

    *out_x = (uint32_t)px;
    *out_y = (uint32_t)py;
    *out_w = cell_w;
    *out_h = cell_h;
    return 1;
}

// The next cell, a row at a time from the top left. 0 after the last one.
static inline int slui_grid_next(slui_grid_t *grid,
                                 uint32_t *out_x, uint32_t *out_y,
                                 uint32_t *out_w, uint32_t *out_h) {
    if (!grid || !out_x || !out_y || !out_w || !out_h) return 0;
    if (grid->cols == 0u || grid->rows == 0u) return 0;

    uint64_t total = (uint64_t)grid->cols * (uint64_t)grid->rows;
    if ((uint64_t)grid->cursor >= total) return 0;

    uint32_t col = grid->cursor % grid->cols;
    uint32_t row = grid->cursor / grid->cols;
    if (!slui_grid_cell(grid, col, row, out_x, out_y, out_w, out_h)) return 0;

    grid->cursor++;
    return 1;
}

// A frame: begin it, draw every control of the window, end it. Starlight
// shows the whole frame at once at slui_end_frame; the next frame replaces
// it. slui_set_font_px sets the size of the text that follows in the frame
// (0: the default size). slui_focus gives the keyboard focus to the control
// <id>, as if the user had reached it with Tab.
void slui_begin_frame(void);
void slui_end_frame(void);
void slui_set_font_px(uint32_t font_px);
void slui_focus(uint32_t id);

// A line of text with its top left at x, y: in the colour r, g, b, or in
// a colour of the theme (slui_label_theme), which follows day and night.
void slui_label(uint32_t x, uint32_t y, const char *text,
                uint8_t r, uint8_t g, uint8_t b);
void slui_label_theme(uint32_t x, uint32_t y, slui_color_token_t token, const char *text);

// A raised button; slui_button_state with enabled 0 greys it out and
// ignores its clicks. A click is SLUI_EVENT_BUTTON with its id.
void slui_button(uint32_t id,
                 uint32_t x, uint32_t y, uint32_t w, uint32_t h,
                 const char *text);
void slui_button_state(uint32_t id,
                       uint32_t x, uint32_t y, uint32_t w, uint32_t h,
                       uint8_t enabled, const char *text);

// The primary button of a group (Conferma, Salva): night, its label in the
// neon accent. Answered with SLUI_EVENT_BUTTON like any button.
void slui_button_primary(uint32_t id,
                         uint32_t x, uint32_t y, uint32_t w, uint32_t h,
                         uint8_t enabled, const char *text);
// The lit key of a group (the = of the Calculator): neon, its label night;
// whiter under the mouse. Answered with SLUI_EVENT_BUTTON (SLUI SDK 1.0.23).
void slui_button_neon(uint32_t id, uint32_t x, uint32_t y, uint32_t w, uint32_t h, const char *text);
// A link (SLUI SDK 1.0.38): text in the link's blue, in the face of slui_face,
// centred in the height h, from x; under the mouse its hover tone and a line
// under it. Only the text is the target (w: at most this wide). A click
// comes as SLUI_EVENT_BUTTON with id, as a button's. "link|rest": rest
// follows the link on the line, in the secondary text (" Â· Strumenti").
void slui_link(uint32_t id, uint32_t x, uint32_t y, uint32_t w, uint32_t h, const char *text);
// A tab of a row of tabs (SLUI SDK 1.0.30; design/pegasus-barra/): a pill of
// w x h, its title on the left (cut with an ellipsis when it does not fit),
// a x at its right. The open one (current) is night with a neon dot, the
// others raised. A click sends SLUI_EVENT_BUTTON with id, a click on the x
// with close_id. An older Starlight draws nothing.
void slui_tab(uint32_t id, uint32_t close_id, uint32_t x, uint32_t y, uint32_t w, uint32_t h, uint8_t current,
              uint8_t enabled, const char *text);
// An item of a menu's panel (SLUI SDK 1.0.31; design/pegasus-barra/, the
// plancia, on a SLUI_SURF_PANEL): by day raised like a button, higher under
// the mouse; at night #1C2440, under the mouse #26305A with a neon hairline.
//   SLUI_MENU_ROW     text (15 px) on the left, hint (a shortcut, mono 12) on
//                     the right: 40 high in the design;
//   SLUI_MENU_TILE    text (12 px) under the app's 22 px icon, drawn after
//                     it at x + (w - 22) / 2, y + (h - 45) / 2;
//   SLUI_MENU_ROUND   a round button, the app's icon in it;
//   SLUI_MENU_DANGER  text (14 px) centred, in the danger colour;
//   SLUI_MENU_SWITCH  text (15 px) on the left, a 40 x 24 switch at the right
//                     (on with SLUI_MENU_ON); the whole row is the switch;
//   SLUI_MENU_OPEN    the bar's button while its panel is open (night, at
//                     night with a neon ring), the app's icon in it.
// SLUI_MENU_CHOSEN draws it as under the mouse: the app's keyboard choice
// (its arrows). A click sends SLUI_EVENT_BUTTON with id. An older Starlight
// draws nothing.
typedef enum {
    SLUI_MENU_ROW = 0,
    SLUI_MENU_TILE = 1,
    SLUI_MENU_ROUND = 2,
    SLUI_MENU_DANGER = 3,
    SLUI_MENU_SWITCH = 4,
    SLUI_MENU_OPEN = 5,
} slui_menu_kind_t;
#define SLUI_MENU_CHOSEN 1u
#define SLUI_MENU_ON 2u
// The item, of one of the kinds above, with SLUI_MENU_CHOSEN and
// SLUI_MENU_ON in flags; hint is SLUI_MENU_ROW's shortcut (or NULL).
void slui_menu_item(uint32_t id, slui_menu_kind_t kind, uint32_t x, uint32_t y, uint32_t w, uint32_t h,
                    uint32_t flags, uint8_t enabled, const char *text, const char *hint);
// A colour to choose (an accent): a round raised button of size x size with
// a dot of r,g,b, larger and glowing when chosen. Answered with
// SLUI_EVENT_BUTTON.
void slui_swatch(uint32_t id, uint32_t x, uint32_t y, uint32_t size,
                 uint8_t r, uint8_t g, uint8_t b, uint8_t chosen, uint8_t enabled);
// A segmented control: options "A|B|C" side by side, one chosen. A click on
// another one, or left/right with the keyboard focus on it, sends
// SLUI_EVENT_SELECT with its index.
void slui_segment(uint32_t id,
                  uint32_t x, uint32_t y, uint32_t w, uint32_t h,
                  uint32_t option_count, uint32_t selected,
                  uint8_t enabled, const char *options_pipe);

// A slider w wide, from min_v to max_v, at value. Moved, it sends
// SLUI_EVENT_SLIDER with the new value: the app keeps it and draws the
// slider with it in the next frame. _state with enabled 0 greys it out.
void slui_slider_u32(uint32_t id,
                     uint32_t x, uint32_t y, uint32_t w,
                     uint32_t min_v, uint32_t max_v, uint32_t value);
void slui_slider_u32_state(uint32_t id,
                           uint32_t x, uint32_t y, uint32_t w,
                           uint32_t min_v, uint32_t max_v, uint32_t value,
                           uint8_t enabled);

// A switch with its label: value 1 on, 0 off. A click sends
// SLUI_EVENT_TOGGLE with the new value.
void slui_toggle(uint32_t id,
                 uint32_t x, uint32_t y, uint32_t w, uint32_t h,
                 uint8_t value, const char *text);
void slui_toggle_state(uint32_t id,
                       uint32_t x, uint32_t y, uint32_t w, uint32_t h,
                       uint8_t value, uint8_t enabled, const char *text);

// A drop-down list of option_count options "A|B|C", the selected one
// shown. A choice sends SLUI_EVENT_SELECT with its index.
void slui_select(uint32_t id,
                 uint32_t x, uint32_t y, uint32_t w, uint32_t h,
                 uint32_t option_count, uint32_t selected,
                 const char *options_pipe);
void slui_select_state(uint32_t id,
                       uint32_t x, uint32_t y, uint32_t w, uint32_t h,
                       uint32_t option_count, uint32_t selected,
                       uint8_t enabled, const char *options_pipe);
// A right-click menu on x, y, w, h: options "A|B|C", answered with
// SLUI_EVENT_CONTEXT_MENU and the index chosen. An option starting with "~"
// is shown but cannot be chosen now (SLUI SDK 1.0.13: "Copia|~Incolla").
void slui_context_menu(uint32_t id,
                       uint32_t x, uint32_t y, uint32_t w, uint32_t h,
                       uint32_t option_count, const char *options_pipe);
// The same, with enabled 0: the area answers no right click.
void slui_context_menu_state(uint32_t id,
                             uint32_t x, uint32_t y, uint32_t w, uint32_t h,
                             uint32_t option_count, uint8_t enabled,
                             const char *options_pipe);
// Before an option's text, and before its "~": it begins a group, with a line
// above it: "Apri|" SLUI_MENU_GROUP "Copia|~Incolla". The line is no option:
// the indices count the options only. In slui_text_menu too (SLUI SDK 1.0.44).
#define SLUI_MENU_GROUP "\035"
// Opens the menu with this id at x, y of the body, for an app that learns
// what is there only after the right click (Pegasus: a page's image or
// link). The menu is given in each frame as always; with w and h 0 no right
// click opens it by itself. A click made meanwhile: it does not open
// (SLUI SDK 1.0.44).
void slui_context_menu_open(uint32_t id, uint32_t x, uint32_t y);

// A text field's menu (the right button on it) is Starlight's: undo, redo,
// cut, copy, paste, paste from the clipboard manager, delete, select all
// (SLUI SDK 1.0.14). These options of the app's come after them, for the
// field with this id, each frame it is drawn: "Incolla e vai|~Altro"
// ("~" first: shown, cannot be chosen now). The choice comes as
// SLUI_EVENT_TEXT_MENU with the field's id and the option's index.
void slui_text_menu(uint32_t field_id, const char *options_pipe);
// What a one-line field shows while it is empty and not focused, in the
// secondary colour ("Cerca un'app"), each frame it is drawn (SLUI SDK 1.0.14).
void slui_text_hint(uint32_t field_id, const char *hint);
// A text area's extras (SLUI SDK 1.0.19, Voyager), in the frame after the
// area: SLUI_TA_* flags.
#define SLUI_TA_LINE_NUMBERS 1u   // the lines' numbers in a column on the left
#define SLUI_TA_CURRENT_LINE 2u   // the caret's line marked while it has the keyboard
#define SLUI_TA_CARET_EVENTS 4u   // SLUI_EVENT_TEXT_CARET when the caret moves
// A one-line field as a browser's address bar (SLUI SDK 1.0.32, Pegasus):
// a click into it while it does not have the keyboard selects all its text
// (typing replaces it), a click while it has it places the caret, a double
// click selects a word, a press dragged selects that range.
#define SLUI_TA_SELECT_ON_FOCUS 8u
// The text in mono cells, a fixed width for each character (SLUI SDK
// 1.0.43, Voyager): an editor of code. Without it a field's text is in the
// interface's face, a theme's font when it has one.
#define SLUI_TA_MONO 16u
void slui_text_area_options(uint32_t id, uint32_t flags);
// What a search found in the area: count ranges of bytes [start, end), as
// pairs in ranges (at most 256 are shown); current is the one shown
// stronger, and the view goes to it when it changes. In the frame, after
// the area; count 0 or no call: none.
void slui_text_area_marks(uint32_t id, const uint32_t *ranges, uint32_t count, uint32_t current);
// The area takes the keyboard and selects [start, end) (bytes; start ==
// end: the caret there), brought into view: "go to line", a search ended.
// A one-line field (slui_text_input) takes it too: Ctrl+L in a browser
// selects the whole address (Starlight of SLUI SDK 1.0.20).
void slui_text_area_select(uint32_t id, uint32_t start, uint32_t end);
// A tip under a control when the mouse rests on it (SLUI SDK 1.0.18): what an
// icon-only button does ("Next picture"). Starlight shows it after a moment,
// hides it at a click or when the mouse leaves. Declared in the frame, after
// the control, every frame it should have it.
void slui_tooltip(uint32_t id, const char *text);
// The same tip over a part of the body that is no control: a button the app
// draws in its own pixels (Orfeus's player). Declared in the frame, every
// frame it should have it, in the same order (SLUI SDK 1.0.25).
void slui_tip_zone(uint32_t x, uint32_t y, uint32_t w, uint32_t h, const char *text);
// A part of the body where a press with the left button on no control is
// the app's (SLUI SDK 1.0.26): Curiosity's rectangle, pressing under the
// last row and dragging. The app then gets SLUI_EVENT_POINTER (DOWN, MOVE,
// UP; value x value2 from the body's top left, 0 when out of it on that
// side; mods the modifiers) until the button is let go, also outside the
// window. A press on a control there is the control's, as always. Declared
// in the frame, every frame it should have it.
void slui_press_zone(uint32_t x, uint32_t y, uint32_t w, uint32_t h);
// A password field: its text shown as asterisks and never copied to the
// clipboard, each frame it is drawn (SLUI SDK 1.0.16). The app still gets
// the real text in SLUI_EVENT_TEXT_INPUT.
void slui_text_secret(uint32_t field_id);

// A one-line field showing text (at most max_chars characters). Each change
// sends SLUI_EVENT_TEXT_INPUT with the whole text, Enter in it a
// SLUI_EVENT_KEY_DOWN; the app keeps the text and gives it back each frame.
// slui_text_area is the same in more lines (SLUI_EVENT_TEXT_AREA), scrolled
// by Starlight. slui_text_input_state and slui_text_area_state with enabled
// 0: read only, greyed out.
void slui_text_input(uint32_t id,
                     uint32_t x, uint32_t y, uint32_t w, uint32_t h,
                     uint32_t max_chars, const char *text);
void slui_text_input_state(uint32_t id,
                           uint32_t x, uint32_t y, uint32_t w, uint32_t h,
                           uint32_t max_chars, uint8_t enabled, const char *text);
void slui_text_area(uint32_t id,
                    uint32_t x, uint32_t y, uint32_t w, uint32_t h,
                    uint32_t max_chars, const char *text);
void slui_text_area_state(uint32_t id,
                          uint32_t x, uint32_t y, uint32_t w, uint32_t h,
                          uint32_t max_chars, uint8_t enabled, const char *text);

// A vertical scroll bar for content_h pixels of content shown in h,
// scrolled by offset. Dragged or wheeled, it sends SLUI_EVENT_SCROLL_V with
// the new offset. slui_panel_input is an invisible area that reports where
// it is pressed: SLUI_EVENT_PANEL_INPUT, x and y scaled to 0..255.
void slui_scroll_v(uint32_t id,
                   uint32_t x, uint32_t y, uint32_t w, uint32_t h,
                   uint32_t content_h, uint32_t offset);
void slui_scroll_v_state(uint32_t id,
                         uint32_t x, uint32_t y, uint32_t w, uint32_t h,
                         uint32_t content_h, uint32_t offset, uint8_t enabled);
void slui_panel_input(uint32_t id,
                      uint32_t x, uint32_t y, uint32_t w, uint32_t h,
                      uint8_t enabled);

// What is drawn after slui_clip_push shows only inside x, y, w, h, until
// the matching slui_clip_pop (a scrolled list's rows).
void slui_clip_push(uint32_t x, uint32_t y, uint32_t w, uint32_t h);
void slui_clip_pop(void);

// A separator line w wide; rectangles filled with a colour (slui_rect), with
// alpha (slui_rect_a), with a colour of the theme (slui_rect_theme,
// slui_rect_a_theme), or with four
// corners' colours blended across it (slui_gradient_fill_2d: top left, top
// right, bottom left, bottom right).
void slui_separator(uint32_t x, uint32_t y, uint32_t w);
void slui_rect(uint32_t x, uint32_t y, uint32_t w, uint32_t h,
               uint8_t r, uint8_t g, uint8_t b);
void slui_gradient_fill_2d(uint32_t x, uint32_t y, uint32_t w, uint32_t h,
                           uint8_t r00, uint8_t g00, uint8_t b00, uint8_t a00,
                           uint8_t r10, uint8_t g10, uint8_t b10, uint8_t a10,
                           uint8_t r01, uint8_t g01, uint8_t b01, uint8_t a01,
                           uint8_t r11, uint8_t g11, uint8_t b11, uint8_t a11);
void slui_rect_a(uint32_t x, uint32_t y, uint32_t w, uint32_t h,
                 uint8_t r, uint8_t g, uint8_t b, uint8_t a);
void slui_rect_theme(uint32_t x, uint32_t y, uint32_t w, uint32_t h, slui_color_token_t token);
void slui_rect_a_theme(uint32_t x, uint32_t y, uint32_t w, uint32_t h, slui_color_token_t token, uint8_t a);
// Drawing beyond the controls (Starlight, Soft UI plan phase 13).
typedef enum {
    SLUI_SURF_RAISED = 0,     // cards and controls at rest
    SLUI_SURF_RAISED_HI = 1,  // under the mouse, a chosen row
    SLUI_SURF_INSET = 2,      // fields, tracks, wells
    SLUI_SURF_FLAT = 3,
    SLUI_SURF_NIGHT = 4,      // the night cards (CPU, network, today)
    SLUI_SURF_NIGHT_GLOW = 5,
    SLUI_SURF_NEON = 6,       // a lit dot or bar
    SLUI_SURF_NIGHT_FLAT = 7, // night with no shadow
    // SLUI SDK 1.0.23 (an older Starlight refuses them): the neon key under
    // the mouse and pressed, and where a dragged file lands: DROP_EDGE, then
    // DROP_FILL 2 px inside it (design/curiosity/, "Trascinare dentro Curiosity").
    SLUI_SURF_NEON_HI = 8,
    SLUI_SURF_NEON_FLAT = 9,
    SLUI_SURF_DROP_EDGE = 10,
    SLUI_SURF_DROP_FILL = 11,
    // SLUI SDK 1.0.26: the rectangle that chooses (design/curiosity/,
    // "Scegliere con un rettangolo"): see-through neon, a 1.5 px neon edge.
    SLUI_SURF_BAND = 12,
    // SLUI SDK 1.0.31: a menu's panel over the window (design/pegasus-barra/,
    // the plancia): by day pearl raised like a window (9/20), at night night
    // with a neon hairline; and a group of rows in it, by day inset, at night
    // #1C2440.
    SLUI_SURF_PANEL = 13,
    SLUI_SURF_PANEL_WELL = 14,
    // A dark card (SLUI SDK 1.0.41): an app's night card, dark by day and at
    // night, apart from the accent (SLUI_SURF_NIGHT), which a theme may colour
    // at night. A Starlight of before draws nothing for it.
    SLUI_SURF_DARK = 15,
} slui_surface_kind_t;

typedef enum {
    SLUI_ALIGN_LEFT = 0,      // the text starts at x
    SLUI_ALIGN_CENTER = 1,    // centred on x
    SLUI_ALIGN_RIGHT = 2,     // ends at x
} slui_align_t;

// A soft surface of any size, its corners rounded by radius.
void slui_surface(slui_surface_kind_t kind, uint32_t x, uint32_t y, uint32_t w, uint32_t h, uint32_t radius);
// The labels after this use that font of Starlight's skin ("ui-30-light",
// "mono-16", "mono-64"...); NULL or "" back to the font size's. Each frame
// starts with the default.
void slui_face(const char *name);
// A label in the face of slui_face, its top at y, starting at x, centred
// on it or ending at it (align); in r, g, b or a colour of the theme.
void slui_label_align(uint32_t x, uint32_t y, slui_align_t align, const char *text,
                      uint8_t r, uint8_t g, uint8_t b);
void slui_label_align_theme(uint32_t x, uint32_t y, slui_align_t align, slui_color_token_t token,
                            const char *text);
// A label in the box x, y, w, h (SLUI SDK 1.0.22), in the face of slui_face:
// in the middle of its height by the rule of the SLUI controls (a button's
// text: its capitals centred), on the left, in the middle or on the right
// of w. For any text that belongs to a box (a number in its circle, a
// button's label, a row by its icon): no guessed "y + 10" (AGENTS.md, the
// design is the implementation).
// A text longer than w is cut there with "..." (SLUI SDK 1.0.40: Starlight
// measures it in the font in use; with a Starlight of before it is not cut).
void slui_label_in(uint32_t x, uint32_t y, uint32_t w, uint32_t h, slui_align_t align, const char *text,
                   uint8_t r, uint8_t g, uint8_t b);
// The same in a colour of the theme, which follows day and night.
void slui_label_in_theme(uint32_t x, uint32_t y, uint32_t w, uint32_t h, slui_align_t align,
                         slui_color_token_t token, const char *text);
// Where a label's y goes for its capitals to sit in the middle of y .. y + h
// (the face of slui_face, as slui_label_in).
uint32_t slui_text_center_y(uint32_t y, uint32_t h);
// A ring of outer diameter size and width thick: the track, then the fill
// clockwise from the top to permille (0..1000), with round ends.
void slui_ring(uint32_t x, uint32_t y, uint32_t size, uint32_t thick, uint32_t permille,
               uint8_t tr, uint8_t tg, uint8_t tb, uint8_t fr, uint8_t fg, uint8_t fb);
// A modal dialog's veil: night at alpha over the whole window, its title bar
// and frame included; what is drawn after it is on top.
void slui_veil(uint8_t alpha);
// A graph of up to 256 values 0..1000 across w: the area under them in the
// fill colour (alpha fa), the line on top.
void slui_graph(uint32_t x, uint32_t y, uint32_t w, uint32_t h, const uint16_t *values, uint32_t count,
                uint8_t lr, uint8_t lg, uint8_t lb, uint8_t fr, uint8_t fg, uint8_t fb, uint8_t fa);
// A mouse gesture's shape (SLUI SDK 1.0.35; the text of peos/gesture.h's
// peos_gesture_format) drawn centred in x, y, w, h: small (a line and a dot
// where it starts, as in a list) or grey dots in r, g, b; the trail with an
// arrow's head where it ends, or the trail, in the theme's neon as on the
// desktop (r, g, b not used) (docs/gesture-plan.md, phase 5).
#define SLUI_GESTURE_SMALL 0u
#define SLUI_GESTURE_ARROW 1u
#define SLUI_GESTURE_TRAIL 2u
#define SLUI_GESTURE_GREY 3u
// The shape, in one of the SLUI_GESTURE_* styles.
void slui_gesture(uint32_t x, uint32_t y, uint32_t w, uint32_t h, uint32_t style, uint8_t r, uint8_t g, uint8_t b,
                  const char *shape);
// A row of a list: title and, under it, subtitle (or NULL). A click
// selects it (SLUI_EVENT_BUTTON), a double click opens it
// (SLUI_EVENT_DOUBLE_CLICK); enabled 0 greys it out.
void slui_list_item(uint32_t id,
                    uint32_t x, uint32_t y, uint32_t w, uint32_t h,
                    uint8_t enabled,
                    const char *title,
                    const char *subtitle);
// A row that opens and closes a section of the window (SLUI SDK 1.0.16):
// the label, and under it detail (what is inside while closed, "hide"
// while open). A click is SLUI_EVENT_BUTTON with id: the app flips open and
// draws the section's rows after it only while open. 34 high.
void slui_disclosure(uint32_t id, uint32_t x, uint32_t y, uint32_t w, uint8_t open, uint8_t enabled,
                     const char *label, const char *detail);

#define SLUI_DIALOG_MAX_TITLE_LINES 2u
#define SLUI_DIALOG_MAX_MSG_LINES   8u
#define SLUI_DIALOG_LINE_CAP        96u

typedef struct {
    uint32_t x;
    uint32_t y;
    uint32_t w;
    uint32_t h;
    uint32_t text_x;
    uint32_t title_y;
    uint32_t msg_y;
    uint32_t btn_y;
    uint32_t cancel_x;
    uint32_t ok_x;
    uint32_t cancel_w;
    uint32_t ok_w;
    uint32_t title_lines_n;
    uint32_t msg_lines_n;
    char title_lines[SLUI_DIALOG_MAX_TITLE_LINES][SLUI_DIALOG_LINE_CAP];
    char msg_lines[SLUI_DIALOG_MAX_MSG_LINES][SLUI_DIALOG_LINE_CAP];
} slui_dialog_t;

typedef enum {
    SLUI_DIALOG_RESULT_NONE = 0,
    SLUI_DIALOG_RESULT_CANCEL = 1,
    SLUI_DIALOG_RESULT_OK = 2,
    SLUI_DIALOG_RESULT_DISCARD = 3,   /* the third button ("Don't save") */
} slui_dialog_result_t;

/* The larger of a and b (for the dialog's layout). */
static inline uint32_t slui_dialog_max_u32(uint32_t a, uint32_t b) {
    return (a > b) ? a : b;
}

/* The length of s in bytes, 0 for NULL (the dialog's helpers need no libc). */
static inline uint32_t slui_dialog_strlen(const char *s) {
    uint32_t n = 0u;
    if (!s) return 0u;
    while (s[n]) n++;
    return n;
}

/* src into dst, cut to cap - 1 bytes and ended with a 0; NULL is "". */
static inline void slui_dialog_copy(char *dst, uint32_t cap, const char *src) {
    uint32_t i = 0u;
    if (!dst || cap == 0u) return;
    if (!src) src = "";
    while (i + 1u < cap && src[i]) {
        dst[i] = src[i];
        i++;
    }
    dst[i] = '\0';
}

/* src cut into lines of at most max_chars_per_line characters, at the
 * spaces where it can, into out (at most max_lines): how many lines. */
static inline uint32_t slui_dialog_wrap_lines(const char *src,
                                              uint32_t max_chars_per_line,
                                              char out[][SLUI_DIALOG_LINE_CAP],
                                              uint32_t max_lines) {
    uint32_t lines = 0u;
    const char *p = src ? src : "";
    if (!out || max_lines == 0u || max_chars_per_line == 0u) return 0u;

    while (*p && lines < max_lines) {
        while (*p == ' ') p++;
        if (*p == '\0') break;

        uint32_t n = 0u;
        const char *start = p;
        const char *last_space = NULL;
        while (p[n] && n < max_chars_per_line) {
            if (p[n] == ' ') last_space = &p[n];
            n++;
        }

        if (p[n] == '\0') {
            slui_dialog_copy(out[lines], SLUI_DIALOG_LINE_CAP, start);
            lines++;
            break;
        }

        if (last_space && last_space > start) {
            uint32_t take = (uint32_t)(last_space - start);
            if (take >= SLUI_DIALOG_LINE_CAP) take = SLUI_DIALOG_LINE_CAP - 1u;
            for (uint32_t i = 0u; i < take; i++) out[lines][i] = start[i];
            out[lines][take] = '\0';
            p = last_space + 1;
        } else {
            uint32_t take = max_chars_per_line;
            if (take >= SLUI_DIALOG_LINE_CAP) take = SLUI_DIALOG_LINE_CAP - 1u;
            for (uint32_t i = 0u; i < take; i++) out[lines][i] = start[i];
            out[lines][take] = '\0';
            p = start + take;
        }
        lines++;
    }
    return lines;
}

// The confirmation dialog (SLUI SDK 1.0.17, docs/system-apps-ux-plan.md
// 1.2): Starlight's veil over the whole window, a raised surface, the title
// (large) and the message, two buttons at the bottom right. The labels say
// what the buttons do ("Elimina", "Riavvia": never "OK"), from the app's
// String.lang. Keys (slui_dialog_map_event): Esc cancels; Enter presses the
// main button, except in a dangerous dialog (SLUI_DIALOG_DANGER: deleting,
// ending a process, erasing a disk), where Enter is Cancel: the action that
// cannot be undone takes a click on it.
#define SLUI_DIALOG_DANGER 1u   /* the action cannot be undone */

static inline void slui_dialog_prepare(slui_dialog_t *dlg,
                                       uint32_t viewport_w, uint32_t viewport_h,
                                       const char *title, const char *message,
                                       uint32_t min_w, uint32_t max_w) {
    const uint32_t margin = 28u, btn_w = 132u, btn_h = 44u, gap = 12u;
    if (!dlg) return;

    if (min_w < 360u) min_w = 360u;
    if (max_w < 460u) max_w = 460u;
    if (max_w < min_w) max_w = min_w;
    if (viewport_w > 40u && max_w > viewport_w - 40u) max_w = viewport_w - 40u;
    if (min_w > max_w) min_w = max_w;

    /* the title 22 px (~12 px a character), the message 14 px (~7.5) */
    {
        uint32_t want = slui_dialog_strlen(message) * 15u / 2u + margin * 2u;
        uint32_t want_title = slui_dialog_strlen(title) * 12u + margin * 2u;
        if (want_title > want) want = want_title;
        if (want < min_w) want = min_w;
        if (want > max_w) want = max_w;
        dlg->w = want;
    }
    dlg->x = (viewport_w > dlg->w) ? ((viewport_w - dlg->w) / 2u) : 0u;
    dlg->text_x = dlg->x + margin;

    dlg->title_lines_n = slui_dialog_wrap_lines(title, (dlg->w - 2u * margin) / 12u,
                                                dlg->title_lines, SLUI_DIALOG_MAX_TITLE_LINES);
    dlg->msg_lines_n = slui_dialog_wrap_lines(message, (dlg->w - 2u * margin) * 2u / 15u,
                                              dlg->msg_lines, SLUI_DIALOG_MAX_MSG_LINES);

    dlg->h = 20u + dlg->title_lines_n * 30u + 14u + dlg->msg_lines_n * 20u + 24u + btn_h + margin;
    if (dlg->h < 190u) dlg->h = 190u;
    if (dlg->h > viewport_h) dlg->h = viewport_h;
    dlg->y = (viewport_h > dlg->h) ? ((viewport_h - dlg->h) / 2u) : 0u;

    dlg->title_y = dlg->y + 26u;
    dlg->msg_y = dlg->title_y + dlg->title_lines_n * 30u + 14u;
    dlg->btn_y = dlg->y + dlg->h - margin - btn_h;

    dlg->ok_w = btn_w;
    dlg->cancel_w = btn_w;
    if (2u * btn_w + gap + 2u * margin > dlg->w) {
        dlg->ok_w = dlg->cancel_w = (dlg->w - 2u * margin - gap) / 2u;
    }
    dlg->ok_x = dlg->x + dlg->w - margin - dlg->ok_w;
    dlg->cancel_x = dlg->ok_x - gap - dlg->cancel_w;
}

/* The dialog with flags (SLUI_DIALOG_DANGER: the main button is Cancel,
 * the action an ordinary one). */
static inline void slui_dialog_draw_flags(const slui_dialog_t *dlg,
                                          uint32_t id_cancel, uint32_t id_ok,
                                          const char *cancel_label,
                                          const char *ok_label,
                                          uint32_t flags) {
    if (!dlg) return;
    /* labels are the app's (String.lang); an app that forgets them gets
     * English, never a fixed language */
    if (!cancel_label) cancel_label = "Cancel";
    if (!ok_label) ok_label = "OK";

    slui_veil(87u);
    slui_surface(SLUI_SURF_RAISED, dlg->x, dlg->y, dlg->w, dlg->h, 28u);
    slui_face("ui-22-mid");
    /* a dangerous dialog's title in the danger colour (red) */
    for (uint32_t i = 0u; i < dlg->title_lines_n; i++) {
        slui_label_theme(dlg->text_x, dlg->title_y + i * 30u,
                         (flags & SLUI_DIALOG_DANGER) ? SLUI_COLOR_DANGER : SLUI_COLOR_TEXT_PRIMARY, dlg->title_lines[i]);
    }
    slui_face("ui-14");
    for (uint32_t i = 0u; i < dlg->msg_lines_n; i++) {
        slui_label_theme(dlg->text_x, dlg->msg_y + i * 20u, SLUI_COLOR_TEXT_SECONDARY, dlg->msg_lines[i]);
    }
    if (flags & SLUI_DIALOG_DANGER) {
        slui_button_primary(id_cancel, dlg->cancel_x, dlg->btn_y, dlg->cancel_w, 44u, 1u, cancel_label);
        slui_button_state(id_ok, dlg->ok_x, dlg->btn_y, dlg->ok_w, 44u, 1u, ok_label);
        /* a red mark under the action that cannot be undone */
        slui_rect_theme(dlg->ok_x + 24u, dlg->btn_y + 44u + 6u, dlg->ok_w - 48u, 2u, SLUI_COLOR_DANGER);
    } else {
        slui_button_state(id_cancel, dlg->cancel_x, dlg->btn_y, dlg->cancel_w, 44u, 1u, cancel_label);
        slui_button_primary(id_ok, dlg->ok_x, dlg->btn_y, dlg->ok_w, 44u, 1u, ok_label);
    }
}

/* The dialog prepared by slui_dialog_prepare, with Cancel and the main
 * button; drawn every frame while it is open, after the window's controls.
 * The viewport and colour tags are not used any more. */
static inline void slui_dialog_draw(const slui_dialog_t *dlg,
                                    uint32_t viewport_w, uint32_t viewport_h,
                                    uint32_t id_cancel, uint32_t id_ok,
                                    const char *title_color_tag,
                                    const char *msg_color_tag,
                                    const char *cancel_label,
                                    const char *ok_label) {
    (void)viewport_w;
    (void)viewport_h;
    (void)title_color_tag;
    (void)msg_color_tag;
    slui_dialog_draw_flags(dlg, id_cancel, id_ok, cancel_label, ok_label, 0u);
}

/* Buttons and keys: Esc cancels, Enter presses the main button (Cancel in a
 * dangerous dialog). The app shows the dialog while it is open and gives it
 * every event first. */
static inline slui_dialog_result_t slui_dialog_map_event_flags(const slui_event_t *ev,
                                                               uint32_t id_cancel,
                                                               uint32_t id_ok,
                                                               uint32_t flags) {
    if (!ev) return SLUI_DIALOG_RESULT_NONE;
    if (ev->type == SLUI_EVENT_BUTTON) {
        if (ev->id == id_cancel) return SLUI_DIALOG_RESULT_CANCEL;
        if (ev->id == id_ok) return SLUI_DIALOG_RESULT_OK;
        return SLUI_DIALOG_RESULT_NONE;
    }
    if (ev->type == SLUI_EVENT_KEY_DOWN) {
        uint32_t k = ev->keycode & 0xFFu;   /* PC set-1: 0x01 Esc, 0x1C Enter (and the keypad's) */
        if (k == 0x01u) return SLUI_DIALOG_RESULT_CANCEL;
        if (k == 0x1Cu) {
            return (flags & SLUI_DIALOG_DANGER) ? SLUI_DIALOG_RESULT_CANCEL : SLUI_DIALOG_RESULT_OK;
        }
    }
    return SLUI_DIALOG_RESULT_NONE;
}

/* The same for an ordinary dialog: Enter presses the main button. */
static inline slui_dialog_result_t slui_dialog_map_event(const slui_event_t *ev,
                                                         uint32_t id_cancel,
                                                         uint32_t id_ok) {
    return slui_dialog_map_event_flags(ev, id_cancel, id_ok, 0u);
}

/* The dialog of work not saved (SLUI SDK 1.0.18, the design "Finestre"):
 * a third button on the left, "Don't save" (discard_label), with the red
 * mark: what it throws away is lost. Cancel and Save (the main one) on the
 * right. Enter saves, Esc cancels. */
static inline void slui_dialog_draw_discard(const slui_dialog_t *dlg,
                                            uint32_t id_cancel, uint32_t id_ok, uint32_t id_discard,
                                            const char *cancel_label, const char *ok_label,
                                            const char *discard_label) {
    if (!dlg) return;
    if (!discard_label) discard_label = "Don't save";
    slui_dialog_draw_flags(dlg, id_cancel, id_ok, cancel_label, ok_label, 0u);
    uint32_t w = dlg->cancel_w, x = dlg->x + 28u;
    if (x + w + 12u > dlg->cancel_x) w = dlg->cancel_x > x + 12u ? dlg->cancel_x - x - 12u : 0u;
    if (w == 0u) return;
    slui_button_state(id_discard, x, dlg->btn_y, w, 44u, 1u, discard_label);
    slui_rect_theme(x + 24u, dlg->btn_y + 44u + 6u, w > 48u ? w - 48u : w, 2u, SLUI_COLOR_DANGER);
}

/* The events of the dialog of work not saved: Cancel, Save (also Enter)
 * or Don't save (SLUI_DIALOG_RESULT_DISCARD); Esc cancels. */
static inline slui_dialog_result_t slui_dialog_map_event_discard(const slui_event_t *ev,
                                                                 uint32_t id_cancel, uint32_t id_ok,
                                                                 uint32_t id_discard) {
    if (ev && ev->type == SLUI_EVENT_BUTTON && ev->id == id_discard) return SLUI_DIALOG_RESULT_DISCARD;
    return slui_dialog_map_event_flags(ev, id_cancel, id_ok, 0u);
}

typedef struct {
    uint32_t x;
    uint32_t y;
    uint32_t w;
    uint32_t h;
    uint32_t spectrum_x;
    uint32_t spectrum_y;
    uint32_t spectrum_w;
    uint32_t spectrum_h;
    uint32_t preview_x;
    uint32_t preview_y;
    uint32_t preview_w;
    uint32_t preview_h;
    uint32_t slider_x;
    uint32_t slider_w;
    uint32_t hue_y;
    uint32_t sat_y;
    uint32_t val_y;
    uint32_t btn_y;
    uint32_t cancel_x;
    uint32_t ok_x;
} slui_color_picker_t;

typedef enum {
    SLUI_COLOR_PICKER_NONE = 0,
    SLUI_COLOR_PICKER_CHANGED = 1,
    SLUI_COLOR_PICKER_CANCEL = 2,
    SLUI_COLOR_PICKER_CONFIRM = 3,
} slui_color_picker_result_t;

/* The colour picker: a dialog with a spectrum (saturation and value), a
 * hue slider, the colour's preview and, if asked, an alpha slider; Cancel
 * and OK. Hue h is 0..359, s, v and a 0..255. hsv_to_rgb and rgb_to_hsv
 * turn one into the other. */
static inline void slui_color_picker_hsv_to_rgb(uint32_t h, uint32_t s, uint32_t v,
                                                uint8_t *r, uint8_t *g, uint8_t *b) {
    uint32_t hi = 0u, f = 0u, p = 0u, q = 0u, t = 0u;
    if (!r || !g || !b) return;
    if (s > 255u) s = 255u;
    if (v > 255u) v = 255u;
    h %= 360u;
    if (s == 0u) {
        *r = (uint8_t)v; *g = (uint8_t)v; *b = (uint8_t)v;
        return;
    }
    hi = h / 60u;
    f = ((h % 60u) * 255u) / 60u;
    p = (v * (255u - s)) / 255u;
    q = (v * (255u - ((s * f) / 255u))) / 255u;
    t = (v * (255u - ((s * (255u - f)) / 255u))) / 255u;
    switch (hi) {
        case 0u: *r = (uint8_t)v; *g = (uint8_t)t; *b = (uint8_t)p; break;
        case 1u: *r = (uint8_t)q; *g = (uint8_t)v; *b = (uint8_t)p; break;
        case 2u: *r = (uint8_t)p; *g = (uint8_t)v; *b = (uint8_t)t; break;
        case 3u: *r = (uint8_t)p; *g = (uint8_t)q; *b = (uint8_t)v; break;
        case 4u: *r = (uint8_t)t; *g = (uint8_t)p; *b = (uint8_t)v; break;
        default: *r = (uint8_t)v; *g = (uint8_t)p; *b = (uint8_t)q; break;
    }
}

/* r, g, b as hue (0..359), saturation and value (0..255). */
static inline void slui_color_picker_rgb_to_hsv(uint8_t r, uint8_t g, uint8_t b,
                                                uint32_t *h, uint32_t *s, uint32_t *v) {
    uint8_t maxc = r;
    uint8_t minc = r;
    uint32_t delta = 0u;
    int32_t ri = (int32_t)r;
    int32_t gi = (int32_t)g;
    int32_t bi = (int32_t)b;
    if (!h || !s || !v) return;
    if (g > maxc) maxc = g;
    if (b > maxc) maxc = b;
    if (g < minc) minc = g;
    if (b < minc) minc = b;

    *v = (uint32_t)maxc;
    delta = (uint32_t)maxc - (uint32_t)minc;
    if (maxc == 0u) {
        *s = 0u;
        *h = 0u;
        return;
    }
    *s = (delta * 255u) / (uint32_t)maxc;
    if (delta == 0u) {
        *h = 0u;
        return;
    }

    if (maxc == r) {
        int32_t base = (60 * (gi - bi)) / (int32_t)delta;
        if (base < 0) base += 360;
        *h = (uint32_t)base;
    } else if (maxc == g) {
        *h = (uint32_t)(120 + ((60 * (bi - ri)) / (int32_t)delta));
    } else {
        *h = (uint32_t)(240 + ((60 * (ri - gi)) / (int32_t)delta));
    }
    *h %= 360u;
}

/* Places the picker (340 x 318) in the middle of a viewport_w x viewport_h
 * window: once when it opens and when the window changes size. */
static inline void slui_color_picker_prepare(slui_color_picker_t *p,
                                             uint32_t viewport_w, uint32_t viewport_h) {
    if (!p) return;
    p->w = 340u;
    p->h = 318u;
    p->x = (viewport_w > p->w) ? ((viewport_w - p->w) / 2u) : 0u;
    p->y = (viewport_h > p->h) ? ((viewport_h - p->h) / 2u) : 0u;

    // SLUI SDK 1.0.42: buttons as the dialogs' (36 high)
    p->spectrum_x = p->x + 20u;
    p->spectrum_y = p->y + 44u;
    p->spectrum_w = 156u;
    p->spectrum_h = 156u;
    p->preview_x = p->x + 192u;
    p->preview_y = p->y + 66u;
    p->preview_w = 128u;
    p->preview_h = 40u;
    p->slider_x = p->x + 84u;
    p->slider_w = 236u;
    p->hue_y = p->y + 214u;
    p->sat_y = p->y + 240u;
    p->val_y = p->y + 240u;
    p->btn_y = p->y + 266u;
    p->ok_x = p->x + 210u;
    p->cancel_x = p->x + 90u;
}

/* The picker's words, in the app's language (SLUI SDK 1.0.42): NULL ones
 * are English. */
typedef struct {
    const char *preview;
    const char *hue;
    const char *alpha;
    const char *cancel;
    const char *ok;
} slui_color_picker_words_t;

/* The picker at h, s, v (and a when show_alpha), with its title and words;
 * drawn every frame while it is open, after the window's controls, with an
 * id for each of its controls. */
static inline void slui_color_picker_draw_words(const slui_color_picker_t *p,
                                                uint32_t viewport_w, uint32_t viewport_h,
                                                uint32_t id_slider_h, uint32_t id_slider_s, uint32_t id_slider_v,
                                                uint32_t id_slider_a, uint32_t id_cancel, uint32_t id_ok,
                                                uint32_t h, uint32_t s, uint32_t v, uint32_t a,
                                                uint8_t show_alpha, const char *title,
                                                const slui_color_picker_words_t *words) {
    uint8_t pr = 0u, pg = 0u, pb = 0u;
    uint32_t selector_x = 0u;
    uint32_t selector_y = 0u;
    slui_color_picker_words_t wd = { "Preview", "Hue", "Alpha", "Cancel", "OK" };
    if (!p) return;
    if (words) {
        if (words->preview) wd.preview = words->preview;
        if (words->hue) wd.hue = words->hue;
        if (words->alpha) wd.alpha = words->alpha;
        if (words->cancel) wd.cancel = words->cancel;
        if (words->ok) wd.ok = words->ok;
    }
    if (!title) title = "Color picker";
    (void)id_slider_v;
    slui_rect_a_theme(0u, 0u, viewport_w, viewport_h, SLUI_COLOR_BG_CANVAS, 160u);
    slui_surface(SLUI_SURF_RAISED, p->x, p->y, p->w, p->h, 18u);
    slui_label_in_theme(p->x + 20u, p->y + 10u, p->w - 40u, 28u, SLUI_ALIGN_LEFT, SLUI_COLOR_TEXT_PRIMARY, title);

    slui_color_picker_hsv_to_rgb(h, 255u, 255u, &pr, &pg, &pb);
    slui_gradient_fill_2d(p->spectrum_x, p->spectrum_y, p->spectrum_w, p->spectrum_h,
                          0u, 0u, 0u, 255u,
                          255u, 255u, 255u, 255u,
                          0u, 0u, 0u, 255u,
                          pr, pg, pb, 255u);
    slui_panel_input(id_slider_s, p->spectrum_x, p->spectrum_y, p->spectrum_w, p->spectrum_h, 1u);
    selector_x = p->spectrum_x + ((v * (p->spectrum_w - 1u)) / 255u);
    selector_y = p->spectrum_y + ((s * (p->spectrum_h - 1u)) / 255u);
    if (selector_x > p->spectrum_x) slui_rect_theme(selector_x - 1u, selector_y, 3u, 1u, SLUI_COLOR_TEXT_PRIMARY);
    if (selector_y > p->spectrum_y) slui_rect_theme(selector_x, selector_y - 1u, 1u, 3u, SLUI_COLOR_TEXT_PRIMARY);

    slui_color_picker_hsv_to_rgb(h, s, v, &pr, &pg, &pb);
    slui_label_in_theme(p->preview_x, p->spectrum_y, p->preview_w, 20u, SLUI_ALIGN_LEFT, SLUI_COLOR_TEXT_SECONDARY,
                        wd.preview);
    slui_rect(p->preview_x, p->preview_y, p->preview_w, p->preview_h, pr, pg, pb);
    if (show_alpha && a < 255u) {
        slui_rect_a(p->preview_x, p->preview_y, p->preview_w, p->preview_h, 255u, 255u, 255u, (uint8_t)(255u - a));
    }

    slui_label_in_theme(p->x + 20u, p->hue_y, p->slider_x - p->x - 28u, 18u, SLUI_ALIGN_LEFT, SLUI_COLOR_TEXT_SECONDARY,
                        wd.hue);
    slui_slider_u32(id_slider_h, p->slider_x, p->hue_y, p->slider_w, 0u, 359u, h);
    if (show_alpha) {
        slui_label_in_theme(p->x + 20u, p->sat_y, p->slider_x - p->x - 28u, 18u, SLUI_ALIGN_LEFT,
                            SLUI_COLOR_TEXT_SECONDARY, wd.alpha);
        slui_slider_u32(id_slider_a, p->slider_x, p->sat_y, p->slider_w, 0u, 255u, a);
    }
    slui_button(id_cancel, p->cancel_x, p->btn_y, 110u, 36u, wd.cancel);
    slui_button_primary(id_ok, p->ok_x, p->btn_y, 110u, 36u, 1u, wd.ok);
}

/* As slui_color_picker_draw_words, its words in English. */
static inline void slui_color_picker_draw(const slui_color_picker_t *p,
                                          uint32_t viewport_w, uint32_t viewport_h,
                                          uint32_t id_slider_h, uint32_t id_slider_s, uint32_t id_slider_v, uint32_t id_slider_a,
                                          uint32_t id_cancel, uint32_t id_ok,
                                          uint32_t h, uint32_t s, uint32_t v, uint32_t a,
                                          uint8_t show_alpha,
                                          const char *title) {
    slui_color_picker_draw_words(p, viewport_w, viewport_h, id_slider_h, id_slider_s, id_slider_v, id_slider_a,
                                 id_cancel, id_ok, h, s, v, a, show_alpha, title, NULL);
}

/* The picker's events, given to it first while it is open: a slider or the
 * spectrum moved writes h, s, v (a) and says CHANGED; Cancel or Esc say
 * CANCEL, OK or Enter CONFIRM; anything else NONE. */
static inline slui_color_picker_result_t slui_color_picker_handle_event(const slui_event_t *ev,
                                                                        uint32_t id_slider_h,
                                                                        uint32_t id_slider_s,
                                                                        uint32_t id_slider_v,
                                                                        uint32_t id_slider_a,
                                                                        uint32_t id_cancel,
                                                                        uint32_t id_ok,
                                                                        uint32_t *h,
                                                                        uint32_t *s,
                                                                        uint32_t *v,
                                                                        uint32_t *a) {
    (void)id_slider_v;
    if (!ev || !h || !s || !v) return SLUI_COLOR_PICKER_NONE;
    if (ev->type == SLUI_EVENT_BUTTON && ev->id == id_cancel) return SLUI_COLOR_PICKER_CANCEL;
    if (ev->type == SLUI_EVENT_BUTTON && ev->id == id_ok) return SLUI_COLOR_PICKER_CONFIRM;
    /* Esc cancels, Enter keeps the colour (SLUI SDK 1.0.17) */
    if (ev->type == SLUI_EVENT_KEY_DOWN && (ev->keycode & 0xFFu) == 0x01u) return SLUI_COLOR_PICKER_CANCEL;
    if (ev->type == SLUI_EVENT_KEY_DOWN && (ev->keycode & 0xFFu) == 0x1Cu) return SLUI_COLOR_PICKER_CONFIRM;
    if (ev->type == SLUI_EVENT_SLIDER && ev->id == id_slider_h) {
        *h = (ev->value > 359u) ? 359u : ev->value;
        return SLUI_COLOR_PICKER_CHANGED;
    }
    if (ev->type == SLUI_EVENT_PANEL_INPUT && ev->id == id_slider_s) {
        *v = (ev->value > 255u) ? 255u : ev->value;
        *s = (ev->value2 > 255u) ? 255u : ev->value2;
        return SLUI_COLOR_PICKER_CHANGED;
    }
    if (a && ev->type == SLUI_EVENT_SLIDER && ev->id == id_slider_a) {
        *a = (ev->value > 255u) ? 255u : ev->value;
        return SLUI_COLOR_PICKER_CHANGED;
    }
    return SLUI_COLOR_PICKER_NONE;
}

typedef struct {
    uint32_t x;
    uint32_t y;
    uint32_t w;
    uint32_t h;
    uint32_t content_h;
    uint32_t offset;
    uint32_t cursor_y;
} slui_scroll_view_t;

// A scrolled list made easy: slui_scroll_view_begin draws the bar at the
// right of x, y, w, h for content_h pixels (offset kept in range) and clips
// to the rest; slui_scroll_view_next gives the box of each row (item_h high,
// spacing after it), 1 when it shows (draw it) and 0 when it is scrolled
// out; slui_scroll_view_end ends the clip. The bar's SLUI_EVENT_SCROLL_V
// gives the new offset.
static inline void slui_scroll_view_begin(slui_scroll_view_t *view,
                                          uint32_t scrollbar_id,
                                          uint32_t x, uint32_t y, uint32_t w, uint32_t h,
                                          uint32_t content_h, uint32_t *offset) {
    if (!view || !offset) return;

    uint32_t max_off = 0u;
    if (content_h > h) max_off = content_h - h;
    if (*offset > max_off) *offset = max_off;

    uint32_t bar_w = (w >= 14u) ? 12u : ((w > 4u) ? (w - 2u) : w);
    uint32_t content_w = (w > (bar_w + 4u)) ? (w - bar_w - 4u) : w;
    uint32_t bar_x = x + ((content_w < w) ? (content_w + 4u) : 0u);

    slui_scroll_v(scrollbar_id, bar_x, y, bar_w, h, content_h, *offset);
    slui_clip_push(x, y, content_w, h);

    view->x = x;
    view->y = y;
    view->w = content_w;
    view->h = h;
    view->content_h = content_h;
    view->offset = *offset;
    view->cursor_y = 0u;
}

// The box of the next row of the scroll view: 1 when it shows.
static inline int slui_scroll_view_next(slui_scroll_view_t *view,
                                        uint32_t item_h, uint32_t spacing,
                                        uint32_t *out_x, uint32_t *out_y,
                                        uint32_t *out_w, uint32_t *out_h) {
    if (!view || !out_x || !out_y || !out_w || !out_h || item_h == 0u) return 0;

    uint32_t logical_y = view->cursor_y;
    uint32_t item_top = logical_y;
    uint32_t item_bottom = logical_y + item_h;
    if (item_bottom < item_top) item_bottom = 0xFFFFFFFFu;

    uint32_t window_top = view->offset;
    uint32_t window_bottom = view->offset + view->h;
    if (window_bottom < window_top) window_bottom = 0xFFFFFFFFu;

    int visible = (item_bottom > window_top && item_top < window_bottom) ? 1 : 0;

    int64_t y64 = (int64_t)view->y + (int64_t)item_top - (int64_t)window_top;
    uint32_t y = (y64 < 0) ? 0u : ((y64 > 0xFFFFFFFFll) ? 0xFFFFFFFFu : (uint32_t)y64);

    uint32_t next = logical_y + item_h;
    if (next >= logical_y && spacing > 0u && next <= 0xFFFFFFFFu - spacing) {
        next += spacing;
    }
    view->cursor_y = next;

    *out_x = view->x;
    *out_y = y;
    *out_w = view->w;
    *out_h = item_h;
    return visible;
}

// The end of the scroll view's rows (its clip).
static inline void slui_scroll_view_end(const slui_scroll_view_t *view) {
    (void)view;
    slui_clip_pop();
}

// A PNG of the file system at path, scaled into x, y, w, h.
void slui_image_file(uint32_t x, uint32_t y, uint32_t w, uint32_t h,
                     const char *path);

// Pixels of the app's own beside the controls (SLUI SDK 1.0.7, release
// 0.11.0 phase 3: the browser's page). The app needs the "shm" capability.
//   slui_pixels_open(w, h): ask Starlight for a surface of w x h; it comes
//     with SLUI_EVENT_PIXELS (ask again, larger, when the window grows).
//   slui_pixels_buffer(): its rows, XRGB8888 (0x00RRGGBB), pitch bytes apart;
//     NULL until it came.
//   slui_pixels(x, y, w, h, sx, sy): in a frame, the part from sx,sy shown at
//     x,y of the body, under what is drawn after it. The mouse comes over
//     the first one's place; more pieces of the buffer in the same frame at
//     the same origin (x - sx, y - sy: over surfaces of the skin drawn after
//     the first) do not move it (SLUI SDK 1.0.41).
//   slui_pixels_damage(x, y, w, h): the pixels changed there between frames
//     (a page arriving, a scroll): Starlight shows them, no new frame needed.
void slui_pixels_open(uint32_t w, uint32_t h);
uint32_t *slui_pixels_buffer(uint32_t *w, uint32_t *h, uint32_t *pitch);
void slui_pixels(uint32_t x, uint32_t y, uint32_t w, uint32_t h, uint32_t sx, uint32_t sy);
// The same, the pixels 0xAARRGGBB premultiplied: blended over what is drawn
// before them (the skin's surfaces under an app's own icons and graphs:
// SLUI SDK 1.0.41, phase 18 of docs/skin-colors-plan.md). A host of before
// draws them opaque: ask slui_host_pixels_alpha() first.
void slui_pixels_alpha(uint32_t x, uint32_t y, uint32_t w, uint32_t h, uint32_t sx, uint32_t sy);
uint8_t slui_host_pixels_alpha(void);
void slui_pixels_damage(uint32_t x, uint32_t y, uint32_t w, uint32_t h);

// The pointer Starlight shows over the app's pixels (SLUI SDK 1.0.9), until
// asked again: an arrow, a hand (a link), an I-beam (text), or none (SLUI
// SDK 1.0.15: an app that draws its own, a game).
typedef enum { SLUI_CURSOR_ARROW = 0, SLUI_CURSOR_HAND = 1, SLUI_CURSOR_TEXT = 2, SLUI_CURSOR_NONE = 3 } slui_cursor_t;
// The pointer over the pixels from now on.
void slui_pixels_cursor(slui_cursor_t cursor);

// The system clipboard (SLUI SDK 1.0.9), the one of Caps and of the text
// fields: copy text into it (slui_clipboard_copy, at most 64 KiB), or ask
// for what it holds (slui_clipboard_request), which comes as
// SLUI_EVENT_CLIPBOARD. What is copied may be a password: Starlight gives it
// only to the app in front, and only just after the user acted there (a key,
// a click, SLUI_CLIP_PASTE). Asked at any other time the event comes with an
// empty text, as if nothing had been copied: ask when the user pastes, not
// to look at what is there.
void slui_clipboard_copy(const char *text, size_t len);
void slui_clipboard_request(void);
// The clipboard manager opens (as when Caps is held); the item chosen there
// comes back as SLUI_EVENT_CLIPCMD SLUI_CLIP_PASTE, to ask for and paste
// ("Paste from the clipboard..." in a menu of the app's, SLUI SDK 1.0.14).
void slui_clipboard_manager(void);

// Pictures on the clipboard (SLUI SDK 1.0.45). They go through shared
// memory: the app needs the "shm" capability. A Starlight before it leaves
// these calls without an answer.
#define SLUI_CLIPBOARD_IMAGE_MAX (16u * 1024u * 1024u)   // pixels
// Copies w x h pixels (0xAARRGGBB, not premultiplied; `pitch` pixels from a
// row to the next, 0: w), with a name for the clipboard manager (a file's;
// NULL or "": none). The pixels are copied before it returns and handed
// over at the next events. 0: too large, or no memory.
int slui_clipboard_copy_image(const uint32_t *px, uint32_t w, uint32_t h, uint32_t pitch, const char *name);
// Asks for what the clipboard holds, a text (SLUI_EVENT_CLIPBOARD) or a
// picture (SLUI_EVENT_CLIPBOARD_IMAGE). An app that takes only text asks with
// slui_clipboard_request: for a picture it gets "" and Starlight tells the
// user that only text goes there.
void slui_clipboard_request_any(void);
// The picture that came: w * h pixels, 0xAARRGGBB, until
// slui_clipboard_image_release or the next one. NULL when there is none.
const uint32_t *slui_clipboard_image(uint32_t *w, uint32_t *h);
void slui_clipboard_image_release(void);
// What the clipboard holds now, for a Paste that is on or off: on = 1 asks to
// be told (SLUI_EVENT_CLIPBOARD_KIND, at once and at every change).
enum { SLUI_CLIPBOARD_NONE = 0, SLUI_CLIPBOARD_TEXT = 1, SLUI_CLIPBOARD_IMAGE = 2 };
void slui_clipboard_watch(int on);
uint32_t slui_clipboard_kind(void);

// Game controllers (SLUI SDK 1.0.33): with on = 1 the app gets
// SLUI_EVENT_GAMEPAD while its window is active (Starlight reads the
// controllers; a window in the background sees none). Rumble asks the
// controller in `slot` to vibrate for duration_ms (at most
// PEOS_GAMEPAD_RUMBLE_MAX_MS; 0 stops it): only while the window is active,
// and it stops when the window stops being active or the app ends.
void slui_gamepad_listen(int on);
// The app can be open more than once (SLUI SDK 1.0.49): with 1, "New window"
// in the dock's menu and the wheel on its tile start it again, each window a
// process of its own with the same rights. Say it once, at the start, if two
// of the app at the same time spoil nothing: what they both write (settings,
// a list of recent files) is read again just before it is written. An app
// that does not say it stays one: opened again, its window comes in front.
void slui_many_windows(int on);
// The gestures (SLUI SDK 1.0.35, docs/gesture-plan.md phase 5): with 1, a
// gesture drawn while the app's window is in front comes to it as a
// SLUI_EVENT_GESTURE instead of doing its action (Settings records one);
// 0 back. slui_gestures_changed: /starlight/config/gestures.cfg was written,
// Starlight reads it again.
void slui_gesture_record(int on);
void slui_gestures_changed(void);
// The controller's rumble (see slui_gamepad_listen): low and high are the
// two motors' strength (0..65535).
void slui_gamepad_rumble(uint32_t slot, uint16_t low, uint16_t high,
                         uint16_t left_trigger, uint16_t right_trigger, uint32_t duration_ms);
// The record of a SLUI_EVENT_GAMEPAD (NULL for any other event): valid until
// the next event is read. time_ns is when the app read it.
const peos_gamepad_record_t *slui_event_gamepad(const slui_event_t *ev);

// Screen capture (SLUI SDK 1.0.34, docs/media-plan.md phase 6: a browser's
// getDisplayMedia). The app needs the "screen.capture" capability in its
// app.ini; without it Starlight refuses (SLUI_EVENT_CAPTURE_LIST with
// SLUI_CAPTURE_DENIED, SLUI_EVENT_CAPTURE_END with SLUI_CAPTURE_END_DENIED).
// It needs "shm" too, to map what Starlight shares (without it: _FAILED,
// SLUI_CAPTURE_END_FAILED).
// The shared memory is described in peos/capture.h.
#define SLUI_CAPTURE_OK 0u
#define SLUI_CAPTURE_DENIED 1u
#define SLUI_CAPTURE_FAILED 2u
#define SLUI_CAPTURE_END_STOPPED 0u     // slui_capture_stop (or a new start)
#define SLUI_CAPTURE_END_SOURCE_GONE 1u // the window closed
#define SLUI_CAPTURE_END_NO_SOURCE 2u   // no such source
#define SLUI_CAPTURE_END_FAILED 3u      // no memory for it
#define SLUI_CAPTURE_END_DENIED 4u      // no "screen.capture"

// One source of the list: entry 0 is always the whole screen
// (PEOS_CAPTURE_KIND_SCREEN, source PEOS_CAPTURE_SOURCE_SCREEN), then the
// open windows in the dock's order. thumb: thumb_w x thumb_h pixels
// (XRGB8888, thumb_pitch bytes a row; NULL when PEOS_CAPTURE_NO_THUMB), valid
// until the next list. bundle: the app's bundle folder, for its icon ("" for
// none); title: the window's title.
typedef struct {
    uint32_t kind;      // PEOS_CAPTURE_KIND_SCREEN or _WINDOW
    uint32_t source;    // what slui_capture_start takes
    uint32_t width, height;   // its full size
    uint32_t flags;     // PEOS_CAPTURE_MINIMIZED, PEOS_CAPTURE_NO_THUMB
    uint32_t thumb_w, thumb_h, thumb_pitch;
    const uint32_t *thumb;
    const char *bundle;
    const char *title;
} slui_capture_source_t;

// Ask for the list, with thumbnails that fit thumb_w x thumb_h (at most
// PEOS_CAPLIST_THUMB_MAX): SLUI_EVENT_CAPTURE_LIST says it came.
void slui_capture_list(uint32_t thumb_w, uint32_t thumb_h);
// The list's sources (0 until one came), and source i of it
// (slui_capture_list_get): 1, or 0.
uint32_t slui_capture_list_count(void);
int slui_capture_list_get(uint32_t i, slui_capture_source_t *out);

// Capture one source (one at a time: a new start ends the last one): its
// frames scaled down to fit max_w x max_h (0: no limit), at most fps a
// second (1..60), and only when it changed. Each comes as
// SLUI_EVENT_CAPTURE_FRAME; the first one at once. A window's frame is its
// inside (title bar and body), without what lies over it; the screen's is
// the composed desktop without the pointer. A minimized window gives no
// frames until it shows again; a closed one ends the capture.
void slui_capture_start(uint32_t source, uint32_t fps, uint32_t max_w, uint32_t max_h);
// Stop: SLUI_EVENT_CAPTURE_END with SLUI_CAPTURE_END_STOPPED follows.
void slui_capture_stop(void);

// The newest frame. pixels: width x height, XRGB8888 (the top byte is not
// defined), pitch bytes a row; valid until the next slui_capture_frame
// (Starlight does not write over it before). dmg_*: what changed since the
// frame this call gave before (all of it when frames were missed: missed
// says how many). 1 with *out filled, 0 when there is none (yet).
typedef struct {
    uint32_t seq;
    uint32_t source;
    uint32_t width, height, pitch;
    const uint32_t *pixels;
    uint32_t dmg_x, dmg_y, dmg_w, dmg_h;
    uint32_t missed;
    uint64_t time_ns;   // when Starlight copied it
} slui_capture_frame_t;
// The newest frame, as said above: 1 with *out filled, 0 when there is none.
int slui_capture_frame(slui_capture_frame_t *out);

// The next event Starlight sent, without waiting: 1 with *out filled, 0
// when there is none now.
int slui_poll_event(slui_event_t *out);

// Waiting for something to do (SLUI SDK 1.0.18; docs/system-apps-ux-plan.md
// 1.7): no work while nothing happens. The app sleeps until Starlight sends
// an event, one of its own descriptors in extra is ready (their revents are
// set: a timer, a watch, a process), or timeout_ms passes
// (SLUI_WAIT_FOREVER: no limit). 1 when something came, 0 at the timeout.
// The loop of an app:
//     for (;;) {
//         if (dirty) draw();
//         while (slui_poll_event(&ev)) handle(&ev);
//         slui_wait(next_tick_ms, NULL, 0);
//     }
#define SLUI_WAIT_FOREVER 0xFFFFFFFFu
int slui_wait(uint32_t timeout_ms, peos_wait_item_t *extra, size_t extra_count);
// One event, waiting at most timeout_ms for it: 1 with *out filled, 0 if none.
int slui_wait_event(slui_event_t *out, uint32_t timeout_ms);

// Languages (SLUI SDK 1.0.6): the app's sentences in the language the user
// chose, from its bundle's resources/<language>/String.lang (peos/lang.h for
// the format), then from resources/en/, then the key itself.
const char *slui_text(const char *key);
// The system's shortcuts are PeOS's own (Caps+A) or the regular ones (Ctrl+C):
// the user chooses in Settings, and the app gets the same SLUI_EVENT_CLIPCMD
// either way. The name to show beside a menu's entry, "Caps+A" or "Ctrl+C"
// (PEOS_SHORTCUT_COPY, _CUT, _PASTE, _UNDO, _REDO: peos/shortcuts.h). A
// sentence that names a key can have a second form, "key@classic=text" in
// String.lang: slui_text takes it with the regular shortcuts (SLUI SDK 1.0.47).
const char *slui_shortcut(peos_shortcut_t which);
uint8_t slui_shortcuts_classic(void);
// The singular or plural: key.one when n is 1, else key.other.
const char *slui_text_n(const char *key, uint32_t n);
// A file of the bundle in the chosen language: resources/<language>/name,
// else resources/en/name, else resources/name.
const char *slui_resource(const char *name);
// The chosen language's code ("en" until Starlight says one).
const char *slui_language(void);
// The app's bundle folder ("/system/apps/voyager.app"), as Starlight said
// it; "" until it does or for a program without one (SLUI SDK 1.0.24).
const char *slui_app_bundle(void);
// A folder the app's "Choose a file" was used in: Starlight keeps the last
// few for this app, in /starlight/config/recent/<bundle>.cfg (newest
// first), which the picker shows as Recent (SLUI SDK 1.0.24).
void slui_recent_dir(const char *dir);
// Versions: the SLUI SDK the app was built with (SLUI_SDK_VERSION_U32), the
// protocol it speaks (slui_protocol_version), the protocol of the Starlight
// it runs in (slui_host_protocol_version: 0 until it answered) and that
// Starlight's capabilities (slui_host_capabilities: its HELLO's).
uint32_t slui_sdk_version_u32(void);
uint32_t slui_protocol_version(void);
uint32_t slui_host_protocol_version(void);
// 1 when the host cuts a slui_label_in to its box itself (SLUI SDK 1.0.40):
// an app need not guess the width of its texts.
uint8_t slui_host_cuts_labels(void);
uint32_t slui_host_capabilities(void);
// The body's size from the last SLUI_EVENT_RESIZE: 0 until the first one.
void slui_viewport(uint32_t *w, uint32_t *h);
// The screen's size from the last SLUI_EVENT_SCREEN (SLUI SDK 1.0.39): 0
// until the first one, and with a Starlight older than that.
void slui_screen_size(uint32_t *w, uint32_t *h);
// What Starlight last said it could not do ("" if nothing). Settings's
// calls: slui_reload_display (Starlight reads the display's settings again),
// slui_reload_theme (the theme's). slui_open_app_bundle opens the app of
// bundle_path, started if it is not.
const char *slui_last_host_error(void);
void slui_reload_display(void);
void slui_reload_theme(void);
// Opens the app of bundle_path. One that is not among the installed ones
// (directly in /apps or /system/apps) opens only if the user says so:
// Starlight asks them, with what that app may do. The caller is not told.
void slui_open_app_bundle(const char *bundle_path);
// Opens the app of bundle_path (started if it is not) and gives it file to
// open, as SLUI_EVENT_OPEN_FILE (SLUI SDK 1.0.12). That app may read the file
// even outside its own folders, until it is closed, if the caller may read
// it too; so may an app a file is dropped on (SLUI_EVENT_DROP_FILE).
void slui_open_file_with(const char *bundle_path, const char *file);
// A folder of the user's, outside those of the app's paths= (SLUI SDK
// 1.0.48): a window of Starlight's opens, the user chooses the folder and
// gives it, or not; the app sees nothing of it. The answer always comes, as
// SLUI_EVENT_GRANTED. Call it when the user presses the button that needs
// it: asked by an app that is not in front, or that the user has not just
// touched, the answer is "nothing given" and no window opens. The folder
// stays the app's the next times too (it need not ask again: keep the path
// in its settings), until the user takes it back in the app's information;
// an app that is not an installed one has it until it closes. The whole
// disk, the system's folders and the private ones are never given.
//   rights  SLUI_GRANT_READ, or SLUI_GRANT_READ_WRITE to write there too
//   start   the folder to show first, or NULL
#define SLUI_GRANT_READ 1u
#define SLUI_GRANT_READ_WRITE 3u
void slui_ask_folder(uint32_t rights, const char *start);
// The same for one file, of the kinds in exts (".iso .chd", NULL: any).
void slui_ask_file(uint32_t rights, const char *exts, const char *start);
// In a widget (peos/slui_widget.h, SLUI SDK 1.0.46): what the app is given
// to open, as SLUI_EVENT_OPEN_FILE, when the widget is clicked where it has
// no control ("" only the app). Said again when it changes.
void slui_widget_opens(const char *file);
// Work not saved (SLUI SDK 1.0.18): while on, closing the window does not
// end the app but sends it SLUI_EVENT_CLOSE_REQUEST. Sent to Starlight only
// when it changes: call it after every change of the app's "dirty" state.
void slui_close_guard(int on);
// The app's window to the dock, as its "-" (SLUI SDK 1.0.23): the answer
// to a SLUI_EVENT_CLOSE_REQUEST of an app whose work goes on (the window of
// the file operations).
void slui_minimize(void);
// Full screen (SLUI SDK 1.0.36; a browser's video): with 1 the window takes
// the whole screen, without its frame, over the dock and the top bar, and
// the app gets all the mouse and the keys; 0 back. Only the window in front;
// the answer comes as SLUI_EVENT_FULLSCREEN (1 if it went, 0 if not), and
// later a 0 when Starlight takes it out (another window, minimized). The
// body grows to the screen (SLUI_EVENT_RESIZE): the app shows its content
// alone, and lets Esc take it back.
void slui_window_fullscreen(int on);
// Dragging files out of the app (SLUI SDK 1.0.21): call it while the left
// button is held, when the drag starts (a press on a file, then a move of a
// few pixels). Starlight shows the files by the pointer from then on, also
// outside the window, and when the button is let go over another app's
// window that app gets SLUI_EVENT_DROP_FILE for each. Esc cancels; let go
// anywhere else nothing happens. The app keeps getting the mouse as before
// (the release too): it should only not take the moves for its own use
// until the button is up. At most SLUI_DRAG_MAX files; paths are absolute.
#define SLUI_DRAG_MAX 16u
void slui_drag_files(const char *const *paths, uint32_t count);
// The list items a drag can start from (SLUI SDK 1.0.22): ids first ..
// first + count - 1. A press on one and a move of a few pixels with the
// button held gives SLUI_EVENT_DRAG_BEGIN instead of the row's click. Once
// is enough (0, 0: none). Files let go on the app's own window come back to
// it as SLUI_EVENT_DROP_FILE (a folder of its own).
void slui_drag_rows(uint32_t first_id, uint32_t count);
// The theme in the app's window: slui_set_accent gives it its own accent
// (and _a with alpha), slui_theme_reset_override goes back to the user's;
// slui_theme_query gives a colour of the theme as the window shows it
// (slui_theme_query_a with its alpha; 1, or 0 for a token that is not one).
void slui_set_accent(uint8_t r, uint8_t g, uint8_t b);
void slui_set_accent_a(uint8_t r, uint8_t g, uint8_t b, uint8_t a);
void slui_theme_reset_override(void);
int slui_theme_query(slui_color_token_t token, uint8_t *r, uint8_t *g, uint8_t *b);
int slui_theme_query_a(slui_color_token_t token, uint8_t *r, uint8_t *g, uint8_t *b, uint8_t *a);

#ifdef __cplusplus
}
#endif
