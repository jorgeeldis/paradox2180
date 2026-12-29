/**
 * Paradox 2180 - speaker: TLV320DAC3100 class-D DAC on J8, fed over I2S
 * (TDM block 0, 16 kHz, 16-bit) by the synthesizer in p2180_synth.c.
 *
 * The DAC's I2C port is on the shared 1.8 V sensor bus (address 0x18), so
 * p2180_env_init() must run first. All calls are safe from any task: they
 * queue a command for the audio task.
 */
#ifndef P2180_AUDIO_H
#define P2180_AUDIO_H

#include <stdbool.h>
#include <stdint.h>
#include "p2180_synth.h"

void p2180_audio_init(void);

void p2180_audio_volume(uint8_t pct);         /* music + effects; siren and SOS stay loud */
void p2180_audio_sfx(syn_sfx_t s);
void p2180_audio_tone(uint16_t hz, uint16_t ms, uint8_t vol);
void p2180_audio_alarm(bool on);
void p2180_audio_sos(bool on);
void p2180_audio_music(syn_music_cmd_t cmd, uint8_t index);

/* Latest music state from the audio task; true when the track changed. */
bool p2180_audio_music_status(uint8_t *index, bool *playing, uint32_t *pos_s);

#endif
