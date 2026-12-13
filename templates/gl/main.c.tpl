// {{APP_NAME}}: an OpenGL app for PeOS (made by new_app.py --template gl).
// OpenGL is Mesa on the GPU (the Intel UHD 630, or virgl in a VM): a
// context from peos_gl_create, each frame drawn by the GPU, copied into the
// window's pixels (peos_gl_swap) and shown (slui_pixels_damage). Needs the
// "gpu" capability (bundle/app.ini); without a GPU the window says why.
#define GL_GLEXT_PROTOTYPES 1
#include <GL/gl.h>
#include <GL/glext.h>
#include <math.h>
#include <stdio.h>

#include <peos/peos.h>
#include <peos/starlight_ui.h>
#include <peos_gl.h>

static uint32_t g_w, g_h, g_sw, g_sh;
static int g_ready;

static void frame(const char *error) {
    slui_begin_frame();
    if (g_ready && !error) {
        slui_pixels(0u, 0u, g_w, g_h, 0u, 0u);
    } else {
        slui_rect(0u, 0u, g_w ? g_w : 1u, g_h ? g_h : 1u, 18, 20, 30);
        if (error) slui_label(20u, 20u, error, 240, 120, 100);
    }
    slui_end_frame();
}

// Events: the body's size, the pixels. 1 when the size changed.
static int pump(const char *error) {
    int resized = 0;
    slui_event_t ev;
    while (slui_poll_event(&ev)) {
        if (ev.type == SLUI_EVENT_RESIZE) {
            uint32_t w = 0, h = 0;
            slui_viewport(&w, &h);
            if (!w || !h) continue;
            resized = w != g_w || h != g_h;
            g_w = w;
            g_h = h;
            if (w > g_sw || h > g_sh || !g_ready) {
                g_sw = w + 64u;
                g_sh = h + 64u;
                g_ready = 0;
                slui_pixels_open(g_sw, g_sh);
            }
            frame(error);
        } else if (ev.type == SLUI_EVENT_PIXELS) {
            g_ready = ev.value > 0u && ev.value2 > 0u;
            frame(error);
        }
    }
    return resized;
}

int main(void) {
    g_w = {{WIDTH}}u;
    g_h = {{HEIGHT}}u;
    frame(NULL);   // hello to Starlight: it answers with the size, then the pixels
    g_w = g_h = 0u;
    for (int i = 0; i < 300 && (!g_w || !g_ready); i++) {
        pump(NULL);
        if (!g_w || !g_ready) peos_sleep(10);
    }
    peos_gl_context *gl = peos_gl_create((int)g_w, (int)g_h, 3, 3, PEOS_GL_CORE);
    if (!gl || peos_gl_make_current(gl) != 0) {
        const char *why = peos_gl_error();
        printf("{{APP_ID}}: no OpenGL: %s\n", why);
        for (;;) {   // the reason in the window, until it is closed
            pump(why);
            frame(why);
            peos_sleep(250);
        }
    }
    uint64_t start = peos_time_ns();
    for (;;) {
        uint64_t t0 = peos_time_ns();
        if (pump(NULL)) peos_gl_resize(gl, (int)g_w, (int)g_h);
        float t = (float)(t0 - start) / 1e9f;
        glViewport(0, 0, (GLsizei)g_w, (GLsizei)g_h);
        glClearColor(0.10f + 0.10f * sinf(t), 0.12f, 0.20f + 0.10f * cosf(t), 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        uint32_t sw = 0, sh = 0, pitch = 0;
        uint32_t *px = g_ready ? slui_pixels_buffer(&sw, &sh, &pitch) : NULL;
        if (px && sw >= g_w && sh >= g_h) {
            peos_gl_swap(gl, px, (int)pitch);
            slui_pixels_damage(0u, 0u, g_w, g_h);
        } else {
            peos_gl_swap(gl, NULL, 0);
        }
        uint64_t spent = peos_time_ns() - t0;   // about 60 frames a second
        if (spent < 16000000ull) peos_sleep((16000000ull - spent) / 1000000ull);
    }
}
