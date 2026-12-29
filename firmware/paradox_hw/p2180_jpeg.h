/**
 * Paradox 2180 - small baseline JPEG encoder (ITU-T T.81), written for this project.
 * RGB565 in, 4:2:0 color out. Width and height must be multiples of 16.
 */
#ifndef P2180_JPEG_H
#define P2180_JPEG_H
#include <stdint.h>

/* quality 1..100. Returns the file size, or 0 if it does not fit in max. */
uint32_t p2180_jpeg_encode(const uint16_t *rgb565, uint32_t w, uint32_t h, uint32_t quality,
                           uint8_t *out, uint32_t max);
#endif
