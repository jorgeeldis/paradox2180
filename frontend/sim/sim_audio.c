/* Paradox 2180 simulator - the board's synthesizer, played through SDL audio,
 * so the PC simulator sounds exactly like the speaker on the device. */
#include <stdio.h>
#include "p2180_synth.h"
#include "sim_data.h"

#if defined(PARADOX_SIM_SDL)
#include <SDL.h>
static SDL_AudioDeviceID dev;
static void cb(void *u, Uint8 *stream, int len) { (void)u; synth_render((int16_t *)stream, (uint32_t)len / 2U); }
#define LOCK()   do { if (dev) SDL_LockAudioDevice(dev); } while (0)
#define UNLOCK() do { if (dev) SDL_UnlockAudioDevice(dev); } while (0)
#else
#define LOCK()   do { } while (0)
#define UNLOCK() do { } while (0)
#endif

void sim_audio_init(void)
{
    synth_init(16000);
#if defined(PARADOX_SIM_SDL)
    if (SDL_InitSubSystem(SDL_INIT_AUDIO) != 0) { printf("[audio] no SDL audio: %s\n", SDL_GetError()); return; }
    SDL_AudioSpec want = { 0 }, have;
    want.freq = 16000; want.format = AUDIO_S16SYS; want.channels = 1; want.samples = 256; want.callback = cb;
    dev = SDL_OpenAudioDevice(NULL, 0, &want, &have, 0);
    if (!dev) { printf("[audio] cannot open audio device: %s\n", SDL_GetError()); return; }
    SDL_PauseAudioDevice(dev, 0);
#endif
}

void sim_audio_volume(uint8_t pct)       { LOCK(); synth_volume(pct); UNLOCK(); }
void sim_audio_sfx(ui_sound_t s)         { LOCK(); synth_sfx((syn_sfx_t)s); UNLOCK(); }
void sim_audio_alarm(bool on)            { LOCK(); synth_alarm(on); UNLOCK(); }
void sim_audio_sos(bool on)              { LOCK(); synth_sos(on); UNLOCK(); }
void sim_audio_music(ui_music_cmd_t c, uint8_t i) { LOCK(); synth_music((syn_music_cmd_t)c, i); UNLOCK(); }
bool sim_audio_status(uint8_t *i, bool *p, uint32_t *s) { LOCK(); bool r = synth_music_status(i, p, s); UNLOCK(); return r; }
