#pragma once

#define assert(x) ((void)0)

// C11: the keyword under its <assert.h> name.
#ifndef __cplusplus
#define static_assert _Static_assert
#endif
