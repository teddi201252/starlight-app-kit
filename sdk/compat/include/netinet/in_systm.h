/* libpeos-compat: netinet/in_systm.h, the BSD network types (n_short,
 * n_long, n_time) old network code names; usrsctp includes it. */
#pragma once
#include <stdint.h>

typedef uint16_t n_short;   /* in network order */
typedef uint32_t n_long;
typedef uint32_t n_time;    /* ms since 00:00 UTC, network order */
