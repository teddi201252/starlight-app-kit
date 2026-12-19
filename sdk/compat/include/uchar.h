/* libpeos-compat: <uchar.h> (C11's char16_t and char32_t; 1.0.0 phase 13:
 * WebKit's simdutf). In C++ they are keywords already. */
#pragma once
#include <stdint.h>
#ifndef __cplusplus
typedef uint_least16_t char16_t;
typedef uint_least32_t char32_t;
#endif
