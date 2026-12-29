/**
 * Paradox 2180 - sound synthesizer (portable C, no RTOS, no libm).
 *
 * Every sound Paradox makes is generated here at run time: touch clicks,
 * alerts, the anti-theft siren, the SOS beacon and the built-in music
 * (original tunes, arranged on the fly from chords + a lead line).
 * The same file runs on the board (p2180_audio.c feeds the speaker DAC)
 * and in the PC simulator (SDL audio), so both sound identical.
 *
 * Not thread-safe: the caller serializes all calls (audio task / SDL lock).
 */
#ifndef P2180_SYNTH_H
#define P2180_SYNTH_H

#include <stdbool.h>
#include <stdint.h>

/* Same order as ui_sound_t in ui_hal.h. */
typedef enum {
    SYN_SFX_TAP = 0,   /* touch on a control                 */
    SYN_SFX_KEY,       /* physical button                    */
    SYN_SFX_OK,        /* code accepted, saved, confirmed    */
    SYN_SFX_ERROR,     /* wrong code, not possible           */
    SYN_SFX_ARM,       /* guard armed                        */
    SYN_SFX_DISARM,    /* guard disarmed                     */
    SYN_SFX_PICKUP,    /* guard: picked up, code requested   */
    SYN_SFX_ALERT,     /* hazard / climate danger            */
    SYN_SFX_WARN,      /* climate warning                    */
    SYN_SFX_COUNT,     /* SOS countdown tick                 */
    SYN_SFX_LISTEN,    /* voice: listening                   */
    SYN_SFX_SHUTTER,   /* photo                              */
    SYN_SFX_BOOT,      /* start-up chime                     */
    SYN_SFX__N
} syn_sfx_t;

typedef enum { SYN_PLAY = 0, SYN_PAUSE, SYN_NEXT, SYN_PREV, SYN_SELECT } syn_music_cmd_t;

void synth_init(uint32_t sample_rate);
void synth_render(int16_t *out, uint32_t n);          /* mono samples */

void synth_volume(uint8_t pct);                       /* music + effects; safety sounds stay loud */
void synth_sfx(syn_sfx_t s);
void synth_tone(uint16_t hz, uint16_t ms, uint8_t vol);  /* plain sine test tone */
void synth_alarm(bool on);                            /* anti-theft siren, loops */
void synth_sos(bool on);                              /* SOS in Morse, loops     */

void synth_music(syn_music_cmd_t cmd, uint8_t index);
uint8_t     synth_song_count(void);
const char *synth_song_title(uint8_t i);
const char *synth_song_artist(void);
uint32_t    synth_song_seconds(uint8_t i);

/* Current music state. Returns true when the track changed since the last call. */
bool synth_music_status(uint8_t *index, bool *playing, uint32_t *pos_s);

#endif
