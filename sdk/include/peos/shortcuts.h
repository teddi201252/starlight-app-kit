#pragma once
#ifdef __cplusplus
extern "C" {
#endif

// The system's shortcuts, in the two ways the user can choose
// (docs/release-1.0.0-plan.md, phase 19): PeOS's own, with Caps held, or the
// regular ones (Ctrl+C). settings.cfg says which: shortcuts=peos|classic.
//
// The one list of their names: Starlight's menus and the apps' (slui_shortcut
// in starlight_ui.h) take them from here.

typedef enum {
    PEOS_SHORTCUT_COPY = 0,
    PEOS_SHORTCUT_CUT,
    PEOS_SHORTCUT_PASTE,
    PEOS_SHORTCUT_UNDO,
    PEOS_SHORTCUT_REDO,
    PEOS_SHORTCUT_COUNT
} peos_shortcut_t;

#define PEOS_SHORTCUTS_PEOS "peos"
#define PEOS_SHORTCUTS_CLASSIC "classic"
// A sentence that names a key has a second form for the regular shortcuts:
// "key@classic=text" beside "key=text" in String.lang.
#define PEOS_LANG_CLASSIC "@classic"

static inline const char *peos_shortcut_name(int classic, peos_shortcut_t which) {
    static const char *const names[2][PEOS_SHORTCUT_COUNT] = {
        { "Caps+A", "Caps+D", "Caps+S", "Caps+Z", "Caps+Y" },
        { "Ctrl+C", "Ctrl+X", "Ctrl+V", "Ctrl+Z", "Ctrl+Y" },
    };
    return (unsigned)which < PEOS_SHORTCUT_COUNT ? names[classic ? 1 : 0][which] : "";
}
#ifdef __cplusplus
}
#endif
