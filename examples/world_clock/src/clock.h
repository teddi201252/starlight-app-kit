#pragma once
// What the window and the widget share: the cities and their time now.
#include <stdint.h>

#include "peos/slui_widget.h"

#define CITIES 8u
extern const char *const k_cities[CITIES];   // the keys of their names in String.lang

typedef struct {
    uint32_t hour, minute;
    int32_t days;        // -1 yesterday, 0 today, 1 tomorrow, seen from UTC
} city_time_t;

city_time_t city_time(uint32_t city);
uint32_t ms_to_next_minute(void);
_Noreturn void city_widget(const slui_widget_t *w);
