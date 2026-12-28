#pragma once

// A widget of the app on Starlight's desktop (SLUI SDK 1.0.46). The app says
// it has one in its app.ini:
//
//   [widget note]
//   title=Note
//   sizes=medium:224x224, large:340x224
//   surface=raised
//   capabilities=fs.read
//
// and Starlight runs the app itself for it, with the arguments
// "--widget note --number 3":
//
//   int main(int argc, char **argv) {
//       slui_widget_t w;
//       if (slui_widget_args(argc, argv, &w)) return note_widget(&w);
//       ... the app's window, as always
//   }
//
// The widget draws with SLUI from 0,0 as a window does, and slui_viewport
// tells its size (SLUI_EVENT_RESIZE). The card under it, its shadow and the
// margin are the theme's. What is different from a window:
//
//   - no keyboard: buttons, toggles, sliders, lists, no text fields;
//   - a click where there is no control opens the app (slui_widget_opens
//     says with which file); slui_context_menu's options go in the widget's
//     own menu, the right button's;
//   - SLUI_EVENT_ACTIVE with value2 1: it is covered, or the screen shows
//     something else. Then it should sleep until the event with value2 0.
//
// number tells two of the same widget apart, the same at each start: the
// app keeps what the user chose for each by it. 0 is the picture in the
// panel where widgets are chosen: nothing is kept for it.

#include "peos/starlight_ui.h"

#include <stdint.h>
#include <string.h>

typedef struct {
    char name[32];       // the NAME of "[widget NAME]"
    uint32_t number;
} slui_widget_t;

static inline int slui_widget_args(int argc, char **argv, slui_widget_t *w) {
    memset(w, 0, sizeof(*w));
    for (int i = 1; i + 1 < argc; i++) {
        if (strcmp(argv[i], "--widget") == 0) {
            size_t n = strlen(argv[i + 1]);
            if (n >= sizeof(w->name)) return 0;
            memcpy(w->name, argv[++i], n + 1u);
        } else if (strcmp(argv[i], "--number") == 0) {
            for (const char *p = argv[++i]; *p >= '0' && *p <= '9'; p++) w->number = w->number * 10u + (uint32_t)(*p - '0');
        }
    }
    return w->name[0] != '\0';
}

// The colours for the texts on the dark card (surface=night): the same by
// day and by night.
#define SLUI_WIDGET_NIGHT_INK 0xE8u, 0xF4u, 0xFFu
#define SLUI_WIDGET_NIGHT_DIM 0x9Fu, 0xB4u, 0xD8u
