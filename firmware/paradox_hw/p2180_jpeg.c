/* Paradox 2180 - baseline JPEG encoder. See p2180_jpeg.h. */
#include <stdbool.h>
#include <string.h>
#include "p2180_jpeg.h"

/* zig-zag position -> row * 8 + column */
static const uint8_t ZZ[64] = {
     0, 1, 8,16, 9, 2, 3,10,17,24,32,25,18,11, 4, 5,12,19,26,33,40,48,41,34,27,20,13, 6, 7,14,21,28,
    35,42,49,56,57,50,43,36,29,22,15,23,30,37,44,51,58,59,52,45,38,31,39,46,53,60,61,54,47,55,62,63 };

/* Example quantization tables of the standard (Annex K.1), row order */
static const uint8_t Q_LUM[64] = {
    16,11,10,16, 24, 40, 51, 61, 12,12,14,19, 26, 58, 60, 55, 14,13,16,24, 40, 57, 69, 56, 14,17,22,29, 51, 87, 80, 62,
    18,22,37,56, 68,109,103, 77, 24,35,55,64, 81,104,113, 92, 49,64,78,87,103,121,120,101, 72,92,95,98,112,100,103, 99 };
static const uint8_t Q_CHR[64] = {
    17,18,24,47,99,99,99,99, 18,21,26,66,99,99,99,99, 24,26,56,99,99,99,99,99, 47,66,99,99,99,99,99,99,
    99,99,99,99,99,99,99,99, 99,99,99,99,99,99,99,99, 99,99,99,99,99,99,99,99, 99,99,99,99,99,99,99,99 };

/* Example Huffman tables (Annex K.3): codes per length 1..16, then the symbols */
static const uint8_t DC_L[16 + 12] = { 0,1,5,1,1,1,1,1,1,0,0,0,0,0,0,0, 0,1,2,3,4,5,6,7,8,9,10,11 };
static const uint8_t DC_C[16 + 12] = { 0,3,1,1,1,1,1,1,1,1,1,0,0,0,0,0, 0,1,2,3,4,5,6,7,8,9,10,11 };
static const uint8_t AC_L[16 + 162] = {
    0,2,1,3,3,2,4,3,5,5,4,4,0,0,1,0x7D,
    0x01,0x02,0x03,0x00,0x04,0x11,0x05,0x12,0x21,0x31,0x41,0x06,0x13,0x51,0x61,0x07,0x22,0x71,0x14,0x32,0x81,0x91,0xA1,0x08,
    0x23,0x42,0xB1,0xC1,0x15,0x52,0xD1,0xF0,0x24,0x33,0x62,0x72,0x82,0x09,0x0A,0x16,0x17,0x18,0x19,0x1A,0x25,0x26,0x27,0x28,
    0x29,0x2A,0x34,0x35,0x36,0x37,0x38,0x39,0x3A,0x43,0x44,0x45,0x46,0x47,0x48,0x49,0x4A,0x53,0x54,0x55,0x56,0x57,0x58,0x59,
    0x5A,0x63,0x64,0x65,0x66,0x67,0x68,0x69,0x6A,0x73,0x74,0x75,0x76,0x77,0x78,0x79,0x7A,0x83,0x84,0x85,0x86,0x87,0x88,0x89,
    0x8A,0x92,0x93,0x94,0x95,0x96,0x97,0x98,0x99,0x9A,0xA2,0xA3,0xA4,0xA5,0xA6,0xA7,0xA8,0xA9,0xAA,0xB2,0xB3,0xB4,0xB5,0xB6,
    0xB7,0xB8,0xB9,0xBA,0xC2,0xC3,0xC4,0xC5,0xC6,0xC7,0xC8,0xC9,0xCA,0xD2,0xD3,0xD4,0xD5,0xD6,0xD7,0xD8,0xD9,0xDA,0xE1,0xE2,
    0xE3,0xE4,0xE5,0xE6,0xE7,0xE8,0xE9,0xEA,0xF1,0xF2,0xF3,0xF4,0xF5,0xF6,0xF7,0xF8,0xF9,0xFA };
static const uint8_t AC_C[16 + 162] = {
    0,2,1,2,4,4,3,4,7,5,4,4,0,1,2,0x77,
    0x00,0x01,0x02,0x03,0x11,0x04,0x05,0x21,0x31,0x06,0x12,0x41,0x51,0x07,0x61,0x71,0x13,0x22,0x32,0x81,0x08,0x14,0x42,0x91,
    0xA1,0xB1,0xC1,0x09,0x23,0x33,0x52,0xF0,0x15,0x62,0x72,0xD1,0x0A,0x16,0x24,0x34,0xE1,0x25,0xF1,0x17,0x18,0x19,0x1A,0x26,
    0x27,0x28,0x29,0x2A,0x35,0x36,0x37,0x38,0x39,0x3A,0x43,0x44,0x45,0x46,0x47,0x48,0x49,0x4A,0x53,0x54,0x55,0x56,0x57,0x58,
    0x59,0x5A,0x63,0x64,0x65,0x66,0x67,0x68,0x69,0x6A,0x73,0x74,0x75,0x76,0x77,0x78,0x79,0x7A,0x82,0x83,0x84,0x85,0x86,0x87,
    0x88,0x89,0x8A,0x92,0x93,0x94,0x95,0x96,0x97,0x98,0x99,0x9A,0xA2,0xA3,0xA4,0xA5,0xA6,0xA7,0xA8,0xA9,0xAA,0xB2,0xB3,0xB4,
    0xB5,0xB6,0xB7,0xB8,0xB9,0xBA,0xC2,0xC3,0xC4,0xC5,0xC6,0xC7,0xC8,0xC9,0xCA,0xD2,0xD3,0xD4,0xD5,0xD6,0xD7,0xD8,0xD9,0xDA,
    0xE2,0xE3,0xE4,0xE5,0xE6,0xE7,0xE8,0xE9,0xEA,0xF2,0xF3,0xF4,0xF5,0xF6,0xF7,0xF8,0xF9,0xFA };

typedef struct { uint16_t code[256]; uint8_t len[256]; } huff_t;

/* One encode at a time (UI task): the work data is static to spare its stack. */
static huff_t   s_h[4];                             /* DC lum, AC lum, DC chr, AC chr */
static float    s_cos[8][8];
static uint8_t  s_q[2][64];
static uint8_t *s_out;
static uint32_t s_n, s_max, s_acc, s_bits;
static bool     s_full;

static void put(uint32_t b) { if (s_n < s_max) s_out[s_n++] = (uint8_t)b; else s_full = true; }
static void put16(uint32_t v) { put(v >> 8); put(v & 0xFFU); }

static void bits(uint32_t v, uint32_t n)
{
    s_acc = (s_acc << n) | (v & ((1UL << n) - 1UL));
    s_bits += n;
    while (s_bits >= 8U) {
        uint32_t b = (s_acc >> (s_bits - 8U)) & 0xFFU;
        put(b);
        if (b == 0xFFU) put(0U);                    /* byte stuffing */
        s_bits -= 8U;
    }
}

static void huff_make(huff_t *h, const uint8_t *t)
{
    uint32_t code = 0U, k = 0U;
    memset(h, 0, sizeof *h);
    for (uint32_t l = 0U; l < 16U; l++, code <<= 1)
        for (uint32_t i = 0U; i < t[l]; i++, k++) { h->code[t[16U + k]] = (uint16_t)code++; h->len[t[16U + k]] = (uint8_t)(l + 1U); }
}

static void setup(uint32_t quality)
{
    static const float C[8] = { 1.0f, 0.98078528f, 0.92387953f, 0.83146961f, 0.70710678f, 0.55557023f, 0.38268343f, 0.19509032f };
    for (uint32_t u = 0U; u < 8U; u++)
        for (uint32_t x = 0U; x < 8U; x++) {        /* cos((2x+1) u pi / 16) from the first quadrant */
            uint32_t a = ((2U * x + 1U) * u) % 32U;
            if (a > 16U) a = 32U - a;
            float c = a <= 7U ? C[a] : (a == 8U ? 0.0f : -C[16U - a]);
            s_cos[u][x] = 0.5f * c * (u ? 1.0f : 0.70710678f);
        }
    if (quality < 1U) quality = 1U;
    if (quality > 100U) quality = 100U;
    uint32_t s = quality < 50U ? 5000U / quality : 200U - 2U * quality;
    for (uint32_t i = 0U; i < 64U; i++) {
        uint32_t a = (Q_LUM[i] * s + 50U) / 100U, b = (Q_CHR[i] * s + 50U) / 100U;
        s_q[0][i] = (uint8_t)(a < 1U ? 1U : a > 255U ? 255U : a);
        s_q[1][i] = (uint8_t)(b < 1U ? 1U : b > 255U ? 255U : b);
    }
    huff_make(&s_h[0], DC_L); huff_make(&s_h[1], AC_L); huff_make(&s_h[2], DC_C); huff_make(&s_h[3], AC_C);
}

static uint32_t size_of(int32_t v) { uint32_t n = 0U, a = (uint32_t)(v < 0 ? -v : v); while (a) { n++; a >>= 1; } return n; }

static void block(const float *px, uint32_t chroma, int32_t *dc)
{
    float t[64];
    int32_t z[64];
    for (uint32_t y = 0U; y < 8U; y++)              /* rows, then columns */
        for (uint32_t u = 0U; u < 8U; u++) {
            float a = 0.0f;
            for (uint32_t x = 0U; x < 8U; x++) a += px[y * 8U + x] * s_cos[u][x];
            t[y * 8U + u] = a;
        }
    for (uint32_t i = 0U; i < 64U; i++) {
        uint32_t v = ZZ[i] >> 3, u = ZZ[i] & 7U;
        float a = 0.0f;
        for (uint32_t y = 0U; y < 8U; y++) a += t[y * 8U + u] * s_cos[v][y];
        a /= (float)s_q[chroma][ZZ[i]];
        z[i] = (int32_t)(a + (a < 0.0f ? -0.5f : 0.5f));
    }
    const huff_t *hd = &s_h[chroma * 2U], *ha = &s_h[chroma * 2U + 1U];
    int32_t d = z[0] - *dc;
    *dc = z[0];
    uint32_t n = size_of(d);
    bits(hd->code[n], hd->len[n]);
    if (n) bits((uint32_t)(d < 0 ? d - 1 : d), n);
    uint32_t run = 0U;
    for (uint32_t i = 1U; i < 64U; i++) {
        if (z[i] == 0) { run++; continue; }
        for (; run > 15U; run -= 16U) bits(ha->code[0xF0], ha->len[0xF0]);
        n = size_of(z[i]);
        uint32_t s = (run << 4) | n;
        bits(ha->code[s], ha->len[s]);
        bits((uint32_t)(z[i] < 0 ? z[i] - 1 : z[i]), n);
        run = 0U;
    }
    if (run) bits(ha->code[0], ha->len[0]);         /* end of block */
}

static void table(uint32_t id, const uint8_t *t, uint32_t n)
{
    put16(0xFFC4U); put16(19U + n); put(id);
    for (uint32_t i = 0U; i < 16U + n; i++) put(t[i]);
}

uint32_t p2180_jpeg_encode(const uint16_t *rgb565, uint32_t w, uint32_t h, uint32_t quality, uint8_t *out, uint32_t max)
{
    if ((w & 15U) || (h & 15U) || !w || !h) return 0U;
    s_out = out; s_max = max; s_n = s_acc = s_bits = 0U; s_full = false;
    setup(quality);

    put16(0xFFD8U);
    static const uint8_t JFIF[] = { 0xFF,0xE0,0,16,'J','F','I','F',0,1,1,0,0,1,0,1,0,0 };
    for (uint32_t i = 0U; i < sizeof JFIF; i++) put(JFIF[i]);
    for (uint32_t k = 0U; k < 2U; k++) {
        put16(0xFFDBU); put16(67U); put(k);
        for (uint32_t i = 0U; i < 64U; i++) put(s_q[k][ZZ[i]]);
    }
    put16(0xFFC0U); put16(17U); put(8U); put16(h); put16(w); put(3U);
    put(1U); put(0x22U); put(0U);  put(2U); put(0x11U); put(1U);  put(3U); put(0x11U); put(1U);
    table(0x00U, DC_L, 12U); table(0x10U, AC_L, 162U); table(0x01U, DC_C, 12U); table(0x11U, AC_C, 162U);
    put16(0xFFDAU); put16(12U); put(3U); put(1U); put(0x00U); put(2U); put(0x11U); put(3U); put(0x11U); put(0U); put(63U); put(0U);

    static float yy[4][64], cb[64], cr[64];
    int32_t dy = 0, db = 0, dr = 0;
    for (uint32_t my = 0U; my < h && !s_full; my += 16U)
        for (uint32_t mx = 0U; mx < w; mx += 16U) {
            memset(cb, 0, sizeof cb);
            memset(cr, 0, sizeof cr);
            for (uint32_t y = 0U; y < 16U; y++) {
                const uint16_t *p = rgb565 + (my + y) * w + mx;
                for (uint32_t x = 0U; x < 16U; x++) {
                    uint32_t c = p[x];
                    float r = (float)(((c >> 11) << 3) | (c >> 13)), g = (float)(((c >> 3) & 0xFCU) | ((c >> 9) & 3U)),
                          b = (float)(((c << 3) & 0xF8U) | ((c >> 2) & 7U));
                    yy[(y >> 3) * 2U + (x >> 3)][(y & 7U) * 8U + (x & 7U)] = 0.299f * r + 0.587f * g + 0.114f * b - 128.0f;
                    uint32_t k = (y >> 1) * 8U + (x >> 1);
                    cb[k] += 0.25f * (-0.168736f * r - 0.331264f * g + 0.5f * b);
                    cr[k] += 0.25f * (0.5f * r - 0.418688f * g - 0.081312f * b);
                }
            }
            for (uint32_t k = 0U; k < 4U; k++) block(yy[k], 0U, &dy);
            block(cb, 1U, &db);
            block(cr, 1U, &dr);
        }
    if (s_bits) bits(0x7FU, 8U - s_bits);           /* pad with ones */
    put16(0xFFD9U);
    return s_full ? 0U : s_n;
}
