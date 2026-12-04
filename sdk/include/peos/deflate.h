#pragma once
#ifdef __cplusplus
extern "C" {
#endif
/* A small deflate compressor (RFC 1951) in a zlib stream (RFC 1950), the
 * other half of inflate.h. LZ77 over hash chains with one step of lazy
 * matching, then per block the smallest of the dynamic Huffman codes, the
 * fixed codes and stored bytes. Deterministic: the same input and level
 * give the same bytes. First user: Pegasus's canvas PNGs (toDataURL).
 * A host test checks it (tests/host/test_deflate.c). */
#include <stddef.h>
#include <stdint.h>

/* The zlib stream of in[0..len) (header, deflate, Adler-32), malloc'd;
 * *out_len its size. level 1 (fast) .. 9 (small); 6 is zlib's default.
 * NULL when out of memory. */
uint8_t *deflate_zlib(const uint8_t *in, size_t len, int level, size_t *out_len);

/* Adler-32 of p[0..n) continued from adler (1 to start). */
uint32_t deflate_adler32(uint32_t adler, const uint8_t *p, size_t n);
#ifdef __cplusplus
}
#endif
