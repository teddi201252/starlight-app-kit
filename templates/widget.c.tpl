// {{APP_NAME}}'s widget "main" on the desktop (peos/slui_widget.h; the guide:
// docs/guides/widgets.md). It draws from 0,0 on a card of the theme, wakes
// once a minute, and sleeps while something covers it.
#include "peos/peos.h"
#include "peos/slui_widget.h"

#include <stdio.h>

static void draw(uint32_t minutes) {
    uint32_t W = 0u, H = 0u;
    slui_viewport(&W, &H);   // the room inside the card
    slui_begin_frame();
    if (W && H) {
        char n[16];
        snprintf(n, sizeof(n), "%u", (unsigned)minutes);
        slui_face("ui-14");
        slui_label_in_theme(4u, 0u, W - 8u, 20u, SLUI_ALIGN_LEFT, SLUI_COLOR_TEXT_SECONDARY, slui_text("widget.main"));
        slui_face("ui-34-light");
        slui_label_in_theme(4u, 24u, W - 8u, H - 24u, SLUI_ALIGN_LEFT, SLUI_COLOR_TEXT_PRIMARY, n);
    }
    slui_end_frame();
}

_Noreturn void widget_main(const slui_widget_t *w) {
    (void)w;   // w->number: two of the same widget apart, for what you keep of each
    uint32_t minutes = 0u;
    uint8_t hidden = 0u, dirty = 1u;
    uint64_t next = peos_time_ns() + 60000000000ull;
    for (;;) {
        slui_event_t ev;
        while (slui_poll_event(&ev)) {
            if (ev.type == SLUI_EVENT_ACTIVE) hidden = ev.value2 != 0u;   // covered, or in sight again
            else dirty = 1u;   // its size, the language, the theme
        }
        uint64_t now = peos_time_ns();
        if (!hidden && now >= next) {
            minutes++;
            next = now + 60000000000ull;
            dirty = 1u;
        }
        if (dirty) {
            draw(minutes);
            dirty = 0u;
        }
        slui_wait(hidden ? SLUI_WAIT_FOREVER : (uint32_t)((next - now) / 1000000ull) + 1u, NULL, 0);
    }
}
