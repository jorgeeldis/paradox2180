/* Host tool: render the Paradox 2180 synth to WAV files for preview/checks. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "p2180_synth.h"

#define RATE 16000
static void wav(const char *path, const int16_t *d, uint32_t n)
{
    FILE *f = fopen(path, "wb"); if (!f) { perror(path); return; }
    uint32_t bytes = n * 2, x; uint16_t y;
    fwrite("RIFF", 1, 4, f); x = 36 + bytes; fwrite(&x, 4, 1, f); fwrite("WAVEfmt ", 1, 8, f);
    x = 16; fwrite(&x, 4, 1, f); y = 1; fwrite(&y, 2, 1, f); y = 1; fwrite(&y, 2, 1, f);
    x = RATE; fwrite(&x, 4, 1, f); x = RATE * 2; fwrite(&x, 4, 1, f); y = 2; fwrite(&y, 2, 1, f); y = 16; fwrite(&y, 2, 1, f);
    fwrite("data", 1, 4, f); fwrite(&bytes, 4, 1, f); fwrite(d, 2, n, f); fclose(f);
}
static void stats(const char *name, const int16_t *d, uint32_t n)
{
    int pk = 0; double ss = 0; uint32_t clip = 0;
    for (uint32_t i = 0; i < n; i++) { int a = abs(d[i]); if (a > pk) pk = a; ss += (double)d[i] * d[i]; if (a >= 31900) clip++; }
    printf("%-22s %6.1fs peak %5d rms %6.0f clip %u\n", name, n / (double)RATE, pk, n ? __builtin_sqrt(ss / n) : 0, clip);
}
int main(int argc, char **argv)
{
    const char *dir = argc > 1 ? argv[1] : ".";
    char path[512];
    synth_init(RATE); synth_volume(80);
    for (uint8_t s = 0; s < synth_song_count(); s++) {
        uint32_t n = (synth_song_seconds(s) + 1) * RATE;
        int16_t *buf = malloc(n * 2);
        synth_init(RATE); synth_volume(80); synth_music(SYN_SELECT, s);
        clock_t t0 = clock(); synth_render(buf, n); double dt = (double)(clock() - t0) / CLOCKS_PER_SEC;
        uint8_t idx; bool pl; uint32_t pos; synth_music_status(&idx, &pl, &pos);
        snprintf(path, sizeof path, "%s/song%u.wav", dir, s + 1); wav(path, buf, n);
        stats(synth_song_title(s), buf, n);
        printf("    %u s, render %.3f s (%.1fx realtime), now idx %u\n", synth_song_seconds(s), dt, (n / (double)RATE) / dt, idx);
        free(buf);
    }
    static const char *FX[] = { "tap","key","ok","error","arm","disarm","pickup","alert","warn","count","listen","shutter","boot" };
    uint32_t n = RATE * 14; int16_t *buf = calloc(n, 2), *p = buf;
    synth_init(RATE); synth_volume(80);
    for (int i = 0; i < SYN_SFX__N; i++) { synth_sfx((syn_sfx_t)i); synth_render(p, RATE * 7 / 10); p += RATE * 7 / 10; }
    snprintf(path, sizeof path, "%s/effects.wav", dir); wav(path, buf, (uint32_t)(p - buf)); stats("effects (13)", buf, (uint32_t)(p - buf));
    (void)FX;
    synth_init(RATE); synth_volume(30); synth_music(SYN_PLAY, 0); synth_render(buf, RATE * 2);
    synth_alarm(true); synth_render(buf + RATE * 2, RATE * 4); synth_alarm(false); synth_render(buf + RATE * 6, RATE * 1);
    snprintf(path, sizeof path, "%s/alarm.wav", dir); wav(path, buf, RATE * 7); stats("music->alarm->music", buf, RATE * 7);
    synth_init(RATE); synth_sos(true); synth_render(buf, RATE * 8);
    snprintf(path, sizeof path, "%s/sos.wav", dir); wav(path, buf, RATE * 8); stats("sos", buf, RATE * 8);
    free(buf);
    return 0;
}
