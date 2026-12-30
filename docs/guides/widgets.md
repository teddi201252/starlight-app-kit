# Widgets for the desktop

An app can have widgets: small cards on the desktop that show something of
it all the time (what plays, a note, the next events). The user adds them
from the desktop's menu, puts them where they like and chooses their size.
They come with PeOS 1.0.0 (SLUI SDK 1.0.46, `peos/slui_widget.h`).

A widget is not another program and has no language of its own. It is your
app, started a second time with the arguments `--widget NAME --number N`,
and it draws with the same SLUI calls as a window. If it ends, only its card
says so: the desktop and your app's window go on.

`python3 scripts/new_app.py --name "My App" --widget` makes a project that
has one. `examples/world_clock` is a complete one.

## Say it in app.ini

One section for each widget, after the app's own keys:

```ini
[widget note]
title=Note
sizes=medium:224x224, large:340x224
surface=raised
capabilities=fs.read
```

| Key | Meaning | Without it |
|---|---|---|
| `[widget NAME]` | Its name for your program: `a-z`, `0-9`, `_`, `-`. At most 8 widgets in an app. | |
| `title` | Its name in the panel. The key `widget.NAME` of `String.lang` is used first, so that it is translated. | the name |
| `sizes` | The sizes it has, the one it starts with first: `small` (112x112), `medium` (340x112), `large` (340x224), or with a measure of yours from 80 to 480 pixels: `medium:224x224`. With two or more, the user chooses in the widget's menu. | `medium` |
| `surface` | `raised`, the theme's pearl card, or `night`, the dark one. | `raised` |
| `capabilities` | The rights it needs. Never more than the app's: ask for less when it needs less. | the app's |

The app's `paths` are the widget's too.

## Draw it

```c
#include "peos/slui_widget.h"

static int note_widget(const slui_widget_t *w) {
    for (;;) {
        slui_event_t ev;
        while (slui_poll_event(&ev)) {
        }
        uint32_t W, H;
        slui_viewport(&W, &H);
        slui_begin_frame();
        slui_label_in_theme(0, 0, W, H, SLUI_ALIGN_CENTER, SLUI_COLOR_TEXT_PRIMARY, w->name);
        slui_end_frame();
        slui_wait(SLUI_WAIT_FOREVER, NULL, 0);
    }
}

int main(int argc, char **argv) {
    slui_widget_t w;
    if (slui_widget_args(argc, argv, &w)) return note_widget(&w);
    /* the app's window, as always */
    return 0;
}
```

- **Draw from 0,0.** `slui_viewport` gives the size there is inside the
  card (`SLUI_EVENT_RESIZE` when it changes). The card, its shadow and its
  margin are the theme's: do not draw your own ground.
- **Colours.** On a raised card use the theme's (`slui_label_theme`,
  `slui_label_in_theme`): they follow day and night and the user's theme. On
  a night card use `SLUI_WIDGET_NIGHT_INK` and `SLUI_WIDGET_NIGHT_DIM`.
- **Texts** go in their box with `slui_label_in_theme`: one that is too long
  is cut with "...".

## The mouse

Buttons, toggles, sliders and lists work as in a window. There is no
keyboard, so no text fields.

- A click where there is no control opens your app. `slui_widget_opens(file)`
  says what it is given to open: it gets it as `SLUI_EVENT_OPEN_FILE`.
- The right button opens the widget's menu, which is Starlight's: the size,
  Open, Edit desktop, Remove. The options of a `slui_context_menu` over the
  widget go in it, and come back as `SLUI_EVENT_CONTEXT_MENU`: this is where
  the user chooses what the widget shows.

## Sleep

A widget is there all day, so it must cost nothing when nothing changes:

- wait with `slui_wait`, never in a loop that asks again and again;
- `SLUI_EVENT_ACTIVE` with `value2` 1 says that it is covered by a window (or
  Artemis, or an app in full screen): stop, and wait with
  `SLUI_WAIT_FOREVER` until the one with `value2` 0;
- in sight, look again as rarely as makes sense. Starlight shows at most 30
  frames a second of a widget.

```c
for (;;) {
    slui_event_t ev;
    while (slui_poll_event(&ev)) {
        if (ev.type == SLUI_EVENT_ACTIVE) hidden = ev.value2 != 0u;
        else dirty = 1u;   /* its size, the language, the theme */
    }
    if (!hidden && peos_time_ns() >= next) { read_again(); next = in_a_minute(); }
    if (dirty) { draw(); dirty = 0u; }
    slui_wait(hidden ? SLUI_WAIT_FOREVER : until(next), NULL, 0);
}
```

## Two of the same

The user can add the same widget twice. `w.number` tells them apart and is
the same at each start: keep what was chosen for each one by its number.
`0` is the picture of the widget in the panel, which is the widget itself
running for a moment: keep nothing for it.

## Try it

Build and copy the app as always, then: the right button on the desktop,
**Add a widget**, **From apps**. What the widget writes goes in the log with
your app's name. When you copy a new version of the app, its widgets start
again by themselves.
