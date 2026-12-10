# Changelog

All notable changes to this module are documented in this file.

## [1.17.0] - 2026-12-10
- From PeOS 0.18.0 (SLUI SDK 1.0.37): game controllers (slui_gamepad_listen, rumble), gestures (peos/gesture.h, slui_gesture_record), screen capture, full screen, SLUI_EVENT_THEME, Bluetooth (bluetoothd's protocol), cameras and microphones, TCP listening, peos_thread_cpu_ns, mprotect and reserved memory for JIT compilers, deflate; compat: what SDL2, SDL3, LÖVE, fheroes2 and PCSX2 need

## [1.16.0] - 2026-11-17
- From PeOS 0.17.0: the GPU calls (peos/gpu.h: devices, buffers, address spaces, queues, virgl resources, transfers, capsets, command streams), the wall clock, time zones (peos/tz.h), SNTP, the screen's light and the battery; compat: BSD sockets and what OpenSSL, ENet, GLFW and Mesa need

## [1.14.0] - 2026-11-11
- `compat/`: libpeos-compat, the C library ports of existing C and C++ programs are built with (POSIX-like files and directories, `pthread.h`, `stdio.h` in full, maths), with its headers and its program entry `crt0.S`; for the `x86_64-peos` cross compiler, not for the kit's own apps
- New libpeos.a (PeOS 0.15.0's release commit)

## [1.13.0] - 2026-11-11
- From PeOS 0.15.0 (SLUI SDK 1.0.15): `SLUI_CURSOR_NONE`, no pointer over the app's pixels (an app that draws its own)
- `peos/thread.h`: threads of the app (`peos_thread_exit`, `peos_tls_set`), a mutex, waiting on a word of memory and waking (`peos_wait_word`, `peos_wake`, `peos_wait_addrs`); `peos/event_abi.h`: `PEOS_WAIT_ADDRS`, `peos_wait_addr_t`; making a thread needs no capability
- `peos/alloc.h`: `peos_memalign`
- `peos/metrics_abi.h`: ABI 6, waits and wakes on words, threads alive
- Every `peos/*.h` has C linkage under C++
- New libpeos.a

## [1.12.0] - 2026-11-10
- From PeOS 0.14.0 (SLUI SDK 1.0.14): `slui_text_menu` and `SLUI_EVENT_TEXT_MENU`, `slui_text_hint`, `slui_clipboard_manager`, `SLUI_CLIP_UNDO` and `SLUI_CLIP_REDO`
- `peos/text_undo.h`: a text field's undo history
- `peos/store.h` (PeStore's catalog and its signature), `peos/appinstall.h` (installing a bundle from a tar stream), `peos/update.h` (PeOS's update: latest.json and the manifest)
- `peos/net.h`: the TCP receive counters in `net_stats_t`
- New libpeos.a

## [1.11.0] - 2026-11-10
- From PeOS 0.13.1 (SLUI SDK 1.0.13): `SLUI_EVENT_CLIPCMD` (Caps+A, Caps+S) also in apps without pixels while no field has the keyboard; context menu options starting with `~` are shown grey and cannot be chosen
- `peos/fileop.h`: copying and moving files and folders a piece at a time, never over a name already there
- `peos/peos.h`: `PEOS_READDIR_MAX` (a listing answers up to 64 KiB)
- New libpeos.a: fileop

## [1.10.0] - 2026-11-09
- From PeOS 0.13.0 (SLUI SDK 1.0.12): `slui_open_file_with` and `SLUI_EVENT_OPEN_FILE` (1.0.12), `SLUI_EVENT_CHAR` also in apps without pixels (1.0.11)
- `peos/music.h` (WAV, FLAC and MP3 decoders, tags, covers) and `peos/musicd.h` (the music service and its queue)
- `peos/http.h`: HttpOnly cookies and the cookies of a page's scripts; `peos/peos.h`: Page Up and Page Down
- New libpeos.a: the decoders, the music client

## [1.9.0] - 2026-11-03
- From PeOS 0.12.0 (SLUI SDK 1.0.10): SYS_MRELEASE and peos_mrelease (peos/syscall.h, peos/peos.h)
- New libpeos.a: memory goes back to the system; SLUI waits up to 2 s for the language and the bundle

## [1.8.0] - 2026-10-30
- From PeOS 0.11.0 (SLUI SDK 1.0.10): `peos/http.h` (HTTP and HTTPS), `peos/tls.h`, `peos/charset.h`; `math.h`, `time.h`, `scanf`, `inttypes.h` formats and more of the C library
- SLUI: pixels of an app's own (`slui_pixels_*`, 1.0.7), the mouse and typed text on them (`SLUI_EVENT_POINTER`, `SLUI_EVENT_CHAR`, 1.0.8), the pointer's shape and the clipboard (`slui_pixels_cursor`, `slui_clipboard_*`, 1.0.9), Caps+A and Caps+S on them (`SLUI_EVENT_CLIPCMD`, 1.0.10)
- New `libpeos.a` (with its new allocator)

## [1.7.1] - 2026-10-28
- peos/lang.h and libpeos: quoted texts keep their spaces

## [1.7.0] - 2026-10-28
- SLUI SDK 1.0.6: `slui_text`, `slui_text_n`, `slui_resource`,
  `slui_language`, `SLUI_EVENT_LANGUAGE` (Starlight's `@SLUI HOST LANG`)
- `peos/lang.h`: the String.lang format and parser, `peos_lang_load`/`_get`
- New `libpeos.a`

## [1.6.1] - 2026-10-28
- `event_abi.h`: mouse records carry `PEOS_INPUT_MOUSE_RELATIVE` or
  `PEOS_INPUT_MOUSE_ABSOLUTE` in `code` (a tablet's position)

## [1.6.0] - 2026-10-27
- Synced from PeOS 1ff0151 (SLUI SDK 1.0.5) with `scripts/sync_sdk.py`
- The whole `userland/include`: the libc headers (`stdio.h`, `string.h`...),
  SDL, and every `peos/` header (notify, net, capability, path scope, event,
  sysinfo, proc, calendar_file...)
- SLUI: Soft UI controls (`slui_button_primary`, `slui_segment`,
  `slui_swatch`), `SLUI_EVENT_RESIZE`, drawing beyond the controls
  (`slui_surface`, `slui_face`, `slui_label_align`, `slui_ring`,
  `slui_graph`, `slui_veil`)
- `peos_sysinfo` (uptime, memory, disk), `peos_proc_list`, `peos_proc_kill`
- New `libpeos.a` and `crt0.S`

## [1.5.0] - 2026-03-06
- Expose SLUI event text as pointer plus length
- Align SDK text event structures with dynamic host buffers

## [1.4.2] - 2026-03-05
- SDK context-menu API/header updates

## [1.4.1] - 2026-03-05
- SDK/header sync for UI behavior

## [1.4.0] - 2026-03-03
- Add nonblocking fread/fwrite wrappers for pipe-safe UI polling

## [1.3.4] - 2026-03-03
- Maintenance update.

## [1.3.3] - 2026-03-03
- Patch maintenance release.

## [1.3.2] - 2026-03-03
- Expose gradient fill and panel input APIs

## [1.3.1] - 2026-03-03
- RGBA theme APIs and color picker alpha slider

## [1.3.0] - 2026-03-03
- Add SLUI themed primitives, theme query, and per-app accent override APIs

## [1.2.2] - 2026-03-02
- Add keyboard event types/modifiers and text area API updates

## [1.2.1] - 2026-02-25
- SDK UI: slui_dialog_* helpers and slui_rect_a alpha primitive

## [1.2.0] - 2026-02-25
- SDK SLUI: nuove primitive (separator, list item) e varianti *_state

## [1.1.0] - 2026-02-25
- Aligned SDK mouse event structures and UI headers for wheel-enabled input.

## [1.0.1] - 2026-02-25
- SDK API: new widgets/events plus scroll view and clip helpers

## [1.0.0] - 2026-02-24
- Aggiunto il versioning.

