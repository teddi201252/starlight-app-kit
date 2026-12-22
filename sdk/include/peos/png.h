#pragma once
#ifdef __cplusplus
extern "C" {
#endif
/* A PNG decoder (docs/skin-colors-plan.md, phase 11): PeOS's own, on
 * inflate.c, for the skins' images (Starlight and slskin, on the host too).
 * Every colour type and bit depth, the palette and tRNS, Adam7. Every
 * chunk's CRC is checked; gamma and colour profiles are not applied.
 * Plain C: malloc for the picture and a buffer of the raw rows. */
#include <stddef.h>
#include <stdint.h>

enum {
    PEOS_PNG_OK = 0,
    PEOS_PNG_ERR_SIGNATURE = -1,   /* not a PNG */
    PEOS_PNG_ERR_CHUNK = -2,       /* a chunk's length, CRC or order */
    PEOS_PNG_ERR_HEADER = -3,      /* IHDR: size 0, a depth the type has not... */
    PEOS_PNG_ERR_TOO_BIG = -4,     /* more pixels than allowed */
    PEOS_PNG_ERR_DATA = -5,        /* the compressed rows: broken, short, long, a bad filter */
    PEOS_PNG_ERR_PALETTE = -6,     /* no PLTE for a palette image, an index past it */
    PEOS_PNG_ERR_MEMORY = -7,
};

#define PEOS_PNG_MAX_PIXELS_DEFAULT (16u * 1024u * 1024u)

/* data, len bytes of a PNG -> *rgba: w * h pixels of R, G, B, A (8 bits
 * each, alpha not premultiplied), malloc'd: the caller frees it. A picture
 * of more than max_pixels (0: PEOS_PNG_MAX_PIXELS_DEFAULT) is refused before
 * anything is allocated. PEOS_PNG_OK or a PEOS_PNG_ERR_*. */
int peos_png_decode(const uint8_t *data, size_t len, uint32_t max_pixels, uint8_t **rgba, uint32_t *w, uint32_t *h);

/* w x h RGBA pixels (alpha not premultiplied) -> *png, a PNG of them,
 * malloc'd (the caller frees it), *len bytes. The rows go in stored deflate
 * blocks: no compression, for small pictures (a theme's miniature, phase 15).
 * PEOS_PNG_OK, or PEOS_PNG_ERR_TOO_BIG / PEOS_PNG_ERR_MEMORY. */
int peos_png_encode(const uint8_t *rgba, uint32_t w, uint32_t h, uint8_t **png, size_t *len);

/* The same from w x h pixels 0xAARRGGBB, compressed, without the alpha when
 * every pixel is opaque: a picture to keep (what is pasted from the
 * clipboard as a file). */
int peos_png_encode_argb(const uint32_t *px, uint32_t w, uint32_t h, uint8_t **png, size_t *len);

/* Only the size, from IHDR (the chunks are not all checked). */
int peos_png_size(const uint8_t *data, size_t len, uint32_t *w, uint32_t *h);
#ifdef __cplusplus
}
#endif
