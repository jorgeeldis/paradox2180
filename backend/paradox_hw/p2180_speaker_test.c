/**
 * Paradox 2180 - speaker bench test (no display needed).
 *
 * Enable with P2180_SPEAKER_TEST 1 in main.c. It runs before the display is
 * touched, starts only the sensor bus and the audio path, then loops:
 *   test tones (440 Hz, 1 kHz, 3 kHz) -> every UI effect -> 12 s of music
 *   -> siren -> SOS, printing each step on the serial terminal.
 */
#include <stdio.h>
#include "FreeRTOS.h"
#include "task.h"
#include "p2180_env.h"
#include "p2180_audio.h"
#include "p2180_speaker_test.h"

static void wait_ms(uint32_t ms) { vTaskDelay(pdMS_TO_TICKS(ms)); }

void p2180_speaker_test(void)
{
    static const char *const FX[SYN_SFX__N] = {
        "tap", "key", "ok", "error", "arm", "disarm", "pickup",
        "alert", "warn", "count", "listen", "shutter", "boot" };

    printf("\r\n[spk] ===== Paradox 2180 speaker test =====\r\n");
    p2180_env_init();                 /* shared I2C bus: the DAC is on it */
    p2180_audio_init();               /* prints "[audio] speaker ready ..." or "DAC ERROR" */
    wait_ms(1500);
    p2180_audio_volume(70);

    for (uint32_t round = 1U; ; round++) {
        printf("[spk] --- round %lu ---\r\n", (unsigned long)round);

        static const uint16_t TONES[] = { 440U, 1000U, 3000U };
        for (unsigned i = 0U; i < sizeof TONES / sizeof TONES[0]; i++) {
            printf("[spk] tone %u Hz, 1 s\r\n", TONES[i]);
            p2180_audio_tone(TONES[i], 1000U, 80U);
            wait_ms(1400);
        }

        for (int i = 0; i < SYN_SFX__N; i++) {
            printf("[spk] effect: %s\r\n", FX[i]);
            p2180_audio_sfx((syn_sfx_t)i);
            wait_ms(900);
        }

        printf("[spk] music: %s, 12 s\r\n", synth_song_title(0));
        p2180_audio_music(SYN_SELECT, 0U);
        wait_ms(12000);
        p2180_audio_music(SYN_PAUSE, 0U);
        wait_ms(800);

        printf("[spk] siren, 3 s (full volume)\r\n");
        p2180_audio_alarm(true);
        wait_ms(3000);
        p2180_audio_alarm(false);
        wait_ms(800);

        printf("[spk] SOS beacon, 6 s (full volume)\r\n");
        p2180_audio_sos(true);
        wait_ms(6000);
        p2180_audio_sos(false);

        printf("[spk] round done, again in 3 s\r\n");
        wait_ms(3000);
    }
}
