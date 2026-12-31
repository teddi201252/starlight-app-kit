# Changelog

All notable changes to this module are documented in this file.

## [Unreleased]
- An app without `paths` reads only its own folder (PeOS 1.0.0): the templates and the examples no longer ask for `/:r`; World Clock keeps its settings in a folder of its own, `/starlight/config/world_clock`
- `make pack` and `make publish` stop on an app.ini PeOS would refuse (`scripts/app_rights.py`); the catalog has each app's folders (`paths`), read from the tar like the capabilities, and PeStore refuses a package that asks for more
- Guide: the default without `paths`, the private places, `network.admin`, the clipboard only after the user's gesture, opening an app outside `/apps`
- SLUI SDK 1.0.48: `slui_ask_folder` and `slui_ask_file`, a folder or a file the user chooses in a window of Starlight's (`SLUI_EVENT_GRANTED`); a file dropped on the app or opened with it can be read outside its `paths`
- SLUI SDK 1.0.49: `slui_many_windows`, an app that can be open more than once: "New window" in the dock

## [0.18.0] - 2026-12-10
- SDK 1.17.0, from PeOS 0.18.0 (SLUI SDK 1.0.37): game controllers, gestures, screen capture, full screen, the theme changed event, Bluetooth, cameras and microphones, TCP listening, memory for JIT compilers; compat: what the real SDL2 and SDL3, LÖVE, fheroes2 and PCSX2 need
- The SDK's libpeos.a from PeOS 0.18.0's release commit

## [0.17.0] - 2026-11-17
- SDK 1.16.0, from PeOS 0.17.0 (SLUI SDK 1.0.16): the GPU calls, the wall clock and time zones, the light and the battery, BSD sockets in compat
- The SDK's libpeos.a from PeOS 0.17.0's release commit

## [0.16.0] - 2026-11-12
- SDK 1.15.0, from PeOS 0.16.0 (SLUI SDK 1.0.16): the disks (`peos/disks.h`: `peos_disks`, `peos_disks_watch`; capability `mount`) and `peos/automount.h`; the Wi-Fi's events (`peos_wifi_watch`), the saved networks (`peos/wifid.h`) and the WPA2 PMK; the watchdog; password fields (`slui_text_secret`); a row that opens a section (`slui_disclosure`); themes (`peos/petheme.h`)
- The SDK's `libpeos.a` from PeOS 0.16.0's release commit

## [0.15.0] - 2026-11-11
- SDK 1.14.0: `sdk/compat/`, libpeos-compat for ports of C and C++ programs (its headers, `libpeos-compat.a`, `crt0.S`), from PeOS 0.15.0; `scripts/sync_sdk.py` copies it too
- The SDK's `libpeos.a` from PeOS 0.15.0's release commit

## [0.14.0] - 2026-11-11
- SDK 1.13.0, from PeOS 0.15.0 (SLUI SDK 1.0.15): threads (`peos/thread.h`), with no capability needed; `SLUI_CURSOR_NONE` over your pixels; `peos_memalign`; every `peos/*.h` usable from C++
- Guide: threads, the pointer that is not there, the `process` capability

## [0.13.0] - 2026-11-10
- SDK 1.12.0, from PeOS 0.14.0 (SLUI SDK 1.0.14): a text field's menu with the app's options (`slui_text_menu`), its hint (`slui_text_hint`), undo and redo (`SLUI_CLIP_UNDO`, `SLUI_CLIP_REDO`, `peos/text_undo.h`), the clipboard manager (`slui_clipboard_manager`)
- PeStore: `make store-keys`, `make store-init`, `make publish`; app.ini gets `version`, `author`, `store_category`; String.lang `store.summary` and `store.description`
- Guide: the field's menu, undo and redo, publishing to PeStore

## [0.12.0] - 2026-11-10
- SDK 1.11.0, from PeOS 0.13.1 (SLUI SDK 1.0.13): Caps+A and Caps+S for apps without pixels, context menu options that are off (`~`), copying and moving files (`peos/fileop.h`)
- Guide: the clipboard keys without pixels, the options that are off, copying and moving

## [0.11.0] - 2026-11-09
- SDK 1.10.0, from PeOS 0.13.0 (SLUI SDK 1.0.12): `slui_open_file_with` and `SLUI_EVENT_OPEN_FILE`, typed characters for apps without pixels, the music (`peos/music.h`, `peos/musicd.h`)
- app.ini: `dock=yes` puts an app in the dock from the start (Starlight 0.16.0); without it the app is only in the app manager until pinned. The template writes it
- Guide: opening a file in another app, the music service

## [0.10.0] - 2026-11-03
- SDK 1.9.0, from PeOS 0.12.0: peos_mrelease, a libpeos that gives memory back to the system
- Guide: 8 px or more between a raised surface and the edge of the body keep its shadow whole

## [0.9.0] - 2026-10-30
- SDK 1.8.0, from PeOS 0.11.0 (SLUI SDK 1.0.10): HTTP and HTTPS (`peos/http.h`, `peos/tls.h`), `peos/charset.h`, a fuller C library (`math.h`, `time.h`, `scanf`)
- Pixels of an app's own (`slui_pixels_*`), with the mouse and the keys on them (`SLUI_EVENT_POINTER`, `SLUI_EVENT_CHAR`), the pointer's shape (`slui_pixels_cursor`), the clipboard (`slui_clipboard_*`) and PeOS's Caps+A / Caps+S (`SLUI_EVENT_CLIPCMD`)

## [0.8.1] - 2026-10-28
- String.lang: a text between double quotes keeps its spaces; check_strings.py reads them so
- SDK 1.7.1

## [0.8.0] - 2026-10-28
- Languages (Technical Alpha plan, phase 4): `slui_text`, `slui_text_n`,
  `slui_resource`, `slui_language`, `SLUI_EVENT_LANGUAGE`; an app's words in
  `resources/<language>/String.lang`, its name in the dock from `title=`
- The template and `new_app.py` create `resources/en/` and `resources/it/`;
  the examples `soft_ui` and `demo_kit` speak English and Italian
- `scripts/check_strings.py` and `make check-strings`: every language has
  English's keys and %-values, and the code's keys exist
- Guide: Languages in `docs/api-reference.md`, how to add one
- SDK 1.7.0

## [0.7.0] - 2026-10-28
- `make pack` (`dist/<id>.app.tar`) and `make serve`: install an app in a
  running PeOS VM with `appget <url>` in Terminale, no rebuild of PeOS
  (Technical Alpha plan, phase 3)
- `docs/api-reference.md`: the manifest, capabilities and paths, every SLUI
  call and event, libpeos (files, time, notifications, network, system
  information), with an example per topic
- SDK 1.6.1

## [0.6.0] - 2026-10-27
- Realigned with PeOS's Soft UI (Starlight plan, phases 1-13): SDK 1.6.0
- `scripts/sync_sdk.py` and `make sync-sdk`: refresh `sdk/` from a PeOS tree
  (`sdk/SOURCE` records the commit)
- `make peos-add`: put an app into a PeOS tree, built into its image
- Template: Soft UI layout that follows the window's size, primary button,
  segmented control, skin fonts
- `new_app.py`: `--category`, `--width`/`--height`, `--min-width`/
  `--min-height`, `--fixed-size`; the manifest template has the new keys
- New example `soft_ui`; `demo_kit` in step with PeOS's
- Build and link flags as PeOS's own apps (non-executable stack)
- Guides: trying an app in PeOS, resizable windows, troubleshooting

## [0.5.0] - 2026-03-06
- Sync App Kit release with SDK text event structure update

## [0.4.2] - 2026-03-05
- SDK context-menu API/header updates

## [0.4.1] - 2026-03-05
- SDK/header sync for UI behavior

## [0.4.0] - 2026-03-03
- Sync SDK headers for nonblocking file descriptor IO bit

## [0.3.3] - 2026-03-03
- Patch maintenance release.

## [0.3.2] - 2026-03-03
- Sync SDK headers for picker panel interactions

## [0.3.1] - 2026-03-03
- Expose updated SDK headers for RGBA theming

## [0.3.0] - 2026-03-03
- Expose themed SLUI APIs and color tokens in app kit SDK

## [0.2.2] - 2026-03-02
- Sync app-kit for SDK keyboard/text-area updates

## [0.2.1] - 2026-02-25
- App Kit patch release aligned with SDK/UI dialog and alpha updates

## [0.2.0] - 2026-02-25
- Allineamento App Kit con release SDK SLUI 1.2

## [0.1.2] - 2026-02-25
- App Kit synced with SDK 1.0.1 and updated demo for scroll clipping

## [0.1.1] - 2026-02-24
- Allineato all'albero PeOS: risorse in examples/<app>/resources copiate nel bundle dist
- Template/scaffold manifest aggiornati con icon= e sezione [resources]

## [0.1.0] - 2026-02-24
- Aggiunto il versioning.

