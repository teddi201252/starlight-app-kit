#pragma once

/* The versions of the kernel's interfaces that the ports' libraries use
 * (docs/ports-sdk-plan.md, phase 2). Those libraries are static, inside each
 * app: an app built against one version carries it, and libpeos (inside the
 * app too) compares it with the kernel's (peos_sysinfo) before opening the
 * device. A different one: the device does not open, and the app says it
 * must be rebuilt, instead of dying later.
 *
 * The rule (AGENTS.md): a change that breaks apps already built raises the
 * number, and goes in the release notes ("OpenGL apps must be rebuilt").
 * Starlight's window protocol has its own (SLUI_PROTOCOL_VERSION). */

/* peos/gpu.h: the GPU object, its buffers, contexts and submissions (Mesa).
 * 1: release 1.0.0 (the buffers of the Intel GPU plan, phase 4b). */
#define PEOS_GPU_ABI 1u

/* peos/audio.h: the playback and capture streams (OpenAL, SDL).
 * 1: release 1.0.0. */
#define PEOS_AUDIO_ABI 1u

/* peos/webview.h: the web view's protocol (an app and webview, WebKit's
 * UIProcess). 1: release 1.0.0 (docs/webkit-port-plan.md, phase 5). The
 * app and webview say theirs in PEOS_WV_HELLO and PEOS_WV_READY. */
#define PEOS_WEBVIEW_ABI 1u

/* What peos_gpu_open and peos_audio_open return when the app's version is
 * not the kernel's (not -1: the device may well be there). */
#define PEOS_E_ABI_MISMATCH (-2)
