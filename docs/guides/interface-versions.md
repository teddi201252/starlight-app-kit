# Interface versions

Some of PeOS's interfaces are used by code that sits inside each app: the
SLUI SDK, and the ports' libraries (Mesa for OpenGL, OpenAL and SDL for
sound). An app built today carries that code with it. Each of these
interfaces has a number, and the number goes up only when a change would
break apps already built.

| Number | Where | What it covers |
|---|---|---|
| `SLUI_PROTOCOL_VERSION` | `peos/starlight_ui.h` | How an app and Starlight talk: the window, its controls, its events. |
| `PEOS_GPU_ABI` | `peos/abi_versions.h` | The GPU: its buffers, contexts and submissions (OpenGL through Mesa). |
| `PEOS_AUDIO_ABI` | `peos/abi_versions.h` | Sound: the playback and capture streams (OpenAL, SDL). |

All three are 1 in PeOS 1.0.

## When a number changes

- The release notes say it, with what to rebuild ("OpenGL apps must be
  rebuilt").
- An app built with the old number does not crash: opening the device
  answers `PEOS_E_ABI_MISMATCH`, and the app says it has to be rebuilt.
- Rebuilding with the new SDK is enough: same source, new number inside.

What is not on this list (libpeos's calls, the files of `/system`) changes
without breaking apps: a call added is new, a call that is there keeps
working.
