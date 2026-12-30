# Troubleshooting

## Inside PeOS

### starbuild: the project has no src/ folder (or no bundle/app.ini)
- Give `starbuild` the project's folder, the one that holds `src/`,
  `bundle/` and `resources/`: `starbuild /projects/hello -o /apps/hello.app`,
  not `/projects/hello/src`.

### starbuild: the compiler stopped
- The lines above it say the file and the line, and what is wrong there.
  Fix it in Voyager (`open /projects/hello/src/main.c`), save and run
  `starbuild` again. The app in `/apps` stays as it was until a build works.

### The app does not show up in the dock
- `dock=yes` in `bundle/app.ini` puts it in the dock; without it, it is in
  the app manager only (Caps+Space, then its name, opens it either way).
- It comes after a few seconds: Starlight looks at `/apps` now and then.
- An app with the name of a system app is ignored: `ls /system/apps` lists
  the names already taken. Pick another folder name (`/apps/mycalc.app`).

### A file or a folder does not open
- An app reads only its own folder and the ones in `paths=` of its `app.ini`
  (PeOS 1.0.0; before, without `paths` it read the whole disk): name the
  folder, for example `paths=/documents:r`.
- Under a wider grant some folders stay closed (`/starlight/config/pegasus`,
  the Wi-Fi's keys...): see Capabilities and paths.

### My project and my app are gone after a restart
- In the live session everything is in memory: copy your project to a USB
  stick (`cp -r /projects/hello /media1/`) before turning off. On an
  installed PeOS, `/projects` and `/apps` stay on the disk.

## In the app

### The window opens but stays see-through, or the app looks frozen
- Starlight waits for the app's first frame. If the layout subtracts from
  the body's size, check what `slui_viewport()` gives before the first
  `SLUI_EVENT_RESIZE`: 0 x 0. `W - 240` is then a huge number, and so is
  everything drawn from it. Lay out for at least app.ini's minimum:

  ```c
  uint32_t W = 0, H = 0;
  slui_viewport(&W, &H);
  if (W < MIN_W) W = MIN_W;
  if (H < MIN_H) H = MIN_H;
  ```

### Controls overlap or get cut when the window is small
- Set `min_width`/`min_height` in `bundle/app.ini` to the smallest size your
  layout works at (or `resizable=0` for a fixed layout).

### A label in a font does not show
- `slui_face()` takes the names of the fonts baked in Starlight's skin
  (`ui-13`, `ui-14`, `ui-15`, `ui-15-mid`, `ui-16`, `ui-16-mid`, `ui-17`,
  `ui-20`, `ui-22-mid`, `ui-24`, `ui-28-light`, `ui-30-light`, `ui-34-light`,
  `mono-12`, `mono-13`, `mono-14`, `mono-16`, `mono-16-bold`, `mono-20`,
  `mono-24`, `mono-30-light`, `mono-32`, `mono-64`). `mono-64` has digits
  only. An unknown name falls back to the default font.

## With the SDK on your computer

### The build fails: the SDK is missing
- Check that these files are in the kit's `sdk/`:
  - `sdk/include/peos/peos.h`
  - `sdk/include/peos/starlight_ui.h`
  - `sdk/crt0.S`
  - `sdk/linker.ld`
  - `sdk/lib/libpeos.a`

### The build fails: `x86_64-elf-gcc` is missing
- The kit builds with an `x86_64-elf-*` cross compiler on your `PATH`. Check
  with `x86_64-elf-gcc --version`. Without one, build inside PeOS instead
  (see Your first app): it needs nothing installed.

### A header or a function is missing (`peos/notify.h`, `slui_surface`)
- The kit is older than the PeOS you target: update it (`git pull` in the
  kit's folder) and build again.
