/* Paradox 2180 simulator - fake sensor data and backend behaviour */
#ifndef PARADOX_SIM_DATA_H
#define PARADOX_SIM_DATA_H

#include <stdbool.h>
#include <stdint.h>
#include "../ui/ui_hal.h"

void sim_data_init(void);

/* events the keyboard shortcuts trigger */
void sim_heat_spike(void);
void sim_hazard_burst(void);

/* called from sim_hal.c */
void sim_scan_running(bool on);
void sim_voice_listen(void);
void sim_nav_recording(bool on);
void sim_music_cmd(ui_music_cmd_t cmd, uint8_t index);

/* sim_audio.c: the board's synthesizer through SDL audio */
void sim_audio_init(void);
void sim_audio_volume(uint8_t pct);
void sim_audio_sfx(ui_sound_t s);
void sim_audio_alarm(bool on);
void sim_audio_sos(bool on);
void sim_audio_music(ui_music_cmd_t c, uint8_t index);
bool sim_audio_status(uint8_t *index, bool *playing, uint32_t *pos_s);

#endif
