/* Paradox 2180 - photo to phone. See p2180_photo.h. */
#include <stdio.h>
#include <stdlib.h>
#include "p2180_jpeg.h"
#include "p2180_link.h"
#include "p2180_photo.h"

#define JPEG_MAX     (48U * 1024U)
#define PIECE        360U               /* bytes per line: 480 characters of base64 */
#define KEEP_FREE    4096U              /* leave room, so an SOS never waits long */
#define ANSWER_MS    20000U

static uint8_t *s_jpg;
static uint32_t s_len, s_pos, s_piece, s_t;
static unsigned s_id;
static bool     s_busy, s_ended, s_got;
static int      s_last;

int p2180_photo_send(const uint16_t *rgb565, uint32_t w, uint32_t h, const char *shapes, const char *when)
{
    p2180_link_state_t st;
    p2180_link_state(&st);
    if (!st.trusted) return -1;
    if (!s_jpg && !(s_jpg = malloc(JPEG_MAX))) { printf("[photo] no memory\r\n"); return -2; }
    s_busy = false;
    s_len = 0U;
    for (uint32_t q = 75U; q >= 35U && !s_len; q -= 20U) s_len = p2180_jpeg_encode(rgb565, w, h, q, s_jpg, JPEG_MAX);
    if (!s_len) return -2;
    s_id++;
    if (!p2180_link_send("{\"t\":\"pic\",\"id\":%u,\"n\":%lu,\"w\":%lu,\"h\":%lu,\"when\":\"%s\",\"sh\":%s}",
                         s_id, (unsigned long)s_len, (unsigned long)w, (unsigned long)h, when, shapes)) return -2;
    s_pos = s_piece = 0U;
    s_ended = s_got = false;
    s_last = -2;
    s_busy = true;
    printf("[photo] %u: %lu bytes\r\n", s_id, (unsigned long)s_len);
    return 0;
}

static void base64(char *o, const uint8_t *d, uint32_t n)
{
    static const char A[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    for (; n > 0U; d += 3, n = n > 3U ? n - 3U : 0U) {
        uint32_t v = (uint32_t)d[0] << 16 | (n > 1U ? (uint32_t)d[1] << 8 : 0U) | (n > 2U ? d[2] : 0U);
        *o++ = A[v >> 18];
        *o++ = A[(v >> 12) & 63U];
        *o++ = n > 1U ? A[(v >> 6) & 63U] : '=';
        *o++ = n > 2U ? A[v & 63U] : '=';
    }
    *o = '\0';
}

void p2180_photo_got(unsigned id) { if (s_busy && id == s_id) s_got = true; }

bool p2180_photo_poll(bool trusted, uint32_t now_ms, int *pct)
{
    static char b[PIECE / 3U * 4U + 1U];
    if (!s_busy) return false;
    int p;
    if (s_got) p = 100;
    else if (!trusted || (s_ended && now_ms - s_t > ANSWER_MS)) p = -1;
    else {
        while (s_pos < s_len && p2180_link_free() > KEEP_FREE) {
            uint32_t n = s_len - s_pos < PIECE ? s_len - s_pos : PIECE;
            base64(b, s_jpg + s_pos, n);
            if (!p2180_link_send("{\"t\":\"pc\",\"i\":%lu,\"d\":\"%s\"}", (unsigned long)s_piece, b)) break;
            s_pos += n;
            s_piece++;
        }
        if (s_pos >= s_len && !s_ended && p2180_link_send("{\"t\":\"pe\",\"id\":%u}", s_id)) { s_ended = true; s_t = now_ms; }
        p = (int)(s_pos * 99U / s_len);
    }
    if (p == 100 || p < 0) { s_busy = false; printf("[photo] %u %s\r\n", s_id, p < 0 ? "failed" : "arrived"); }
    if (p == s_last) return false;
    s_last = p;
    *pct = p;
    return true;
}
