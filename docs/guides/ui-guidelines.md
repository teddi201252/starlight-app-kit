# Interface guidelines

Every PeOS app behaves the same way, so that what a person learns in one
works in all the others. These are the rules the system apps follow; an app
on PeStore follows them too.

## Shortcuts

One way for each thing. The user chooses PeOS's shortcuts (Caps) or the
regular ones (Ctrl+C) in Settings; the table has PeOS's:

| Keys | What they do |
|---|---|
| **Ctrl** + a letter | The app's commands: Ctrl+S saves, Ctrl+F searches. |
| **Caps** + A, D, S | The clipboard: Caps+A copies, Caps+D cuts, Caps+S pastes. Caps+Z undoes, Caps+Y redoes. |
| **Caps** + other keys | The windows and the system: Starlight's, not the app's. |
| Enter | Confirms: the default button, the field's value. |
| Esc | Cancels: closes a dialog, leaves a mode. |
| Delete | Removes what is chosen (to the bin when there is one). |
| F2 | Renames what is chosen. |

Do not add Ctrl+C, Ctrl+V or Ctrl+X yourself: who wants them turns them on
for every app, and yours gets the same events. Show a menu's keys with
`slui_shortcut`, so they are the chosen ones. The
text fields of the SLUI SDK already do all of this; your app gets the
clipboard keys as `SLUI_EVENT_CLIPCMD` for what it draws itself.

A key held down repeats: do an action on the first press
(`SLUI_EVENT_KEY_DOWN`), not on every `KEY_REPEAT`.

## Controller buttons

Where an app says which button to press on a game controller, it uses the
same symbols as the rest of PeOS, the same for every controller:

- the four buttons on the right: a diamond of four dots, the one to press
  filled; the cross on the left the same way;
- shoulders and triggers by name: **L1**, **R1**, **L2**, **R2**;
- Menu: three lines; View: two windows; the Guide button: PeOS's sun;
- in one colour, the accent; never letters like A or B, and never one
  brand's symbols.

## The look: Soft UI

Starlight's style is Soft UI: pearl grey surfaces that stand out or sink
in, night panels for what belongs to the system, one accent (neon blue).
The SLUI controls already have it, by day and by night; drawing your own,
use `slui_surface` and the theme's colours (`SLUI_COLOR_*`), never fixed
greys, so the night theme works by itself.

- No margin around the app: the window's body starts at its edge, and the
  margin is Starlight's frame's (the theme in use's, the same for every
  app). Draw from 0,0 to `slui_viewport`; the room between the app's own
  parts stays yours.
- Panels, buttons and fields are the skin's (`slui_surface`, the SLUI
  controls): a dark panel is `SLUI_SURF_DARK`, the accent (chosen,
  primary) `SLUI_SURF_NIGHT`. Pixels of the app's own (a graph, a picture,
  icons) go over the surfaces with `slui_pixels_alpha`, clear where it
  draws nothing.
- Text sits in the middle of its box (`slui_label_in`), measured, never
  moved by eye.
- Everything has a state under the mouse, chosen, chosen and under the
  mouse, and turned off: check them all, by day and by night.
- An app works at the smallest size its `app.ini` allows
  (`min_width`, `min_height`), and follows the window when it grows.

## Words

- The words an app shows are in `resources/<language>/String.lang`, at least
  `it` and `en` (see [Languages](../api-reference.md#languages)).
- Generic: say what the app does, for any device; no tips made for one
  product or one brand.
