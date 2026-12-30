// The widget "city": the time in one city. The right button's menu has the
// cities; the one chosen is kept by the widget's number, so two widgets show
// two cities. It draws once a minute, and not at all while it is covered.
#include "clock.h"

#include "peos/peos.h"

#include <stdio.h>
#include <string.h>

#define ID_CITIES 1u

#define DIR "/starlight/config/world_clock"   // app.ini's paths=: the only folder it may write

static void path_of(uint32_t number, char *out, size_t cap) {
    snprintf(out, cap, DIR "/widget-%u.cfg", (unsigned)number);
}

static uint32_t city_kept(uint32_t number) {
    char path[64], buf[8];
    size_t n = 0u;
    path_of(number, path, sizeof(path));
    // A new widget starts from its number: the second one is not the first again.
    if (peos_read_file(path, strlen(path), buf, sizeof(buf), &n) < 0 || n == 0u || buf[0] < '0' || buf[0] >= '0' + (int)CITIES)
        return (number + 1u) % CITIES;
    return (uint32_t)(buf[0] - '0');
}

static void city_keep(uint32_t number, uint32_t city) {
    char path[64];
    if (number == 0u) return;   // the picture in the panel
    path_of(number, path, sizeof(path));
    (void)peos_mkdir(DIR, sizeof(DIR) - 1u);   // there already: no matter
    FILE *f = fopen(path, "w");
    if (!f) return;
    fprintf(f, "%u\n", (unsigned)city);
    fclose(f);
}

static void draw(uint32_t city) {
    uint32_t W, H;
    slui_viewport(&W, &H);
    slui_begin_frame();
    if (W && H) {
        city_time_t c = city_time(city);
        char t[8], cities[256] = "";
        size_t at = 0u;
        snprintf(t, sizeof(t), "%02u:%02u", (unsigned)c.hour, (unsigned)c.minute);
        const char *day = slui_text(c.days < 0 ? "yesterday" : c.days > 0 ? "tomorrow" : "today");
        if (W < 200u) {   // small: the city over the time
            slui_face("ui-14");
            slui_label_in_theme(0u, 14u, W, 20u, SLUI_ALIGN_CENTER, SLUI_COLOR_TEXT_SECONDARY, slui_text(k_cities[city]));
            slui_face("mono-24");
            slui_label_in_theme(0u, 40u, W, 30u, SLUI_ALIGN_CENTER, SLUI_COLOR_TEXT_PRIMARY, t);
        } else {
            slui_face("ui-18-mid");
            slui_label_in_theme(8u, H / 2u - 26u, W - 150u, 26u, SLUI_ALIGN_LEFT, SLUI_COLOR_TEXT_PRIMARY,
                                slui_text(k_cities[city]));
            slui_face("ui-14");
            slui_label_in_theme(8u, H / 2u + 2u, W - 150u, 22u, SLUI_ALIGN_LEFT, SLUI_COLOR_TEXT_SECONDARY, day);
            slui_face("mono-32");
            slui_label_in_theme(W - 140u, 0u, 132u, H, SLUI_ALIGN_RIGHT, SLUI_COLOR_TEXT_PRIMARY, t);
        }
        for (uint32_t i = 0u; i < CITIES; i++)
            at += (size_t)snprintf(cities + at, sizeof(cities) - at, "%s%s", i ? "|" : "", slui_text(k_cities[i]));
        slui_context_menu(ID_CITIES, 0u, 0u, W, H, CITIES, cities);   // they go in the widget's menu
    }
    slui_end_frame();
}

_Noreturn void city_widget(const slui_widget_t *w) {
    uint32_t city = city_kept(w->number);
    uint8_t hidden = 0u;
    for (;;) {
        if (!hidden) draw(city);
        slui_event_t ev;
        slui_wait(hidden ? SLUI_WAIT_FOREVER : ms_to_next_minute(), NULL, 0);
        while (slui_poll_event(&ev)) {
            if (ev.type == SLUI_EVENT_ACTIVE) hidden = ev.value2 != 0u;   // covered: nothing to do
            if (ev.type == SLUI_EVENT_CONTEXT_MENU && ev.id == ID_CITIES && ev.value < CITIES) {
                city = ev.value;
                city_keep(w->number, city);
            }
        }
    }
}
