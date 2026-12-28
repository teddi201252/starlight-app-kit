// World Clock: the time in eight cities. A plain list in the window; the
// widget is in widget.c.
#include "clock.h"

#include "peos/peos.h"
#include "peos/starlight_ui.h"
#include "peos/tz.h"

#include <stdio.h>

const char *const k_cities[CITIES] = { "city.rome", "city.london", "city.newyork", "city.losangeles",
                                       "city.saopaulo", "city.dubai", "city.tokyo", "city.sydney" };
static const char *const k_zones[CITIES] = { "Europe/Rome", "Europe/London", "America/New_York", "America/Los_Angeles",
                                             "America/Sao_Paulo", "Asia/Dubai", "Asia/Tokyo", "Australia/Sydney" };

city_time_t city_time(uint32_t city) {
    int64_t utc = (int64_t)(peos_time_wall_ns() / 1000000000ull);
    int64_t t = utc + peos_tz_offset_at(peos_tz_find(k_zones[city % CITIES]), utc);
    city_time_t c = { (uint32_t)(t / 3600 % 24), (uint32_t)(t / 60 % 60), (int32_t)(t / 86400 - utc / 86400) };
    return c;
}

uint32_t ms_to_next_minute(void) {
    return 60000u - (uint32_t)(peos_time_wall_ns() / 1000000ull % 60000ull) + 1u;
}

static void render(void) {
    uint32_t W = 0u, H = 0u;
    slui_viewport(&W, &H);
    if (W < 320u) W = 320u;
    if (H < 300u) H = 300u;
    slui_begin_frame();
    uint32_t row = H / CITIES;
    for (uint32_t i = 0u; i < CITIES; i++) {
        city_time_t c = city_time(i);
        char t[8];
        snprintf(t, sizeof(t), "%02u:%02u", (unsigned)c.hour, (unsigned)c.minute);
        slui_face("ui-18");
        slui_label_in_theme(8u, i * row, W - 120u, row, SLUI_ALIGN_LEFT, SLUI_COLOR_TEXT_PRIMARY, slui_text(k_cities[i]));
        slui_face("mono-24");
        slui_label_in_theme(W - 108u, i * row, 100u, row, SLUI_ALIGN_RIGHT, SLUI_COLOR_TEXT_PRIMARY, t);
        if (i) slui_separator(8u, i * row, W - 16u);
    }
    slui_end_frame();
}

int main(int argc, char **argv) {
    slui_widget_t w;
    if (slui_widget_args(argc, argv, &w)) city_widget(&w);   // on the desktop, not in a window
    for (;;) {
        render();
        slui_event_t ev;
        slui_wait(ms_to_next_minute(), NULL, 0);
        while (slui_poll_event(&ev)) {
        }
    }
}
