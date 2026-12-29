/* Paradox 2180 - voice commands: PDM microphone -> DEEPCRAFT keyword model.
 *
 * The kit's PDM mic (P8_5 clock, P8_6 data, PDM0 channel 2) is read at
 * 16 kHz, 16 bit. Samples go to the DEEPCRAFT model (voicecommand.c,
 * 2 s window, a prediction every ~0.25 s). A command is reported only after
 * it wins several predictions in a row (more for SOS), then a cooldown. */
#ifndef P2180_VOICE_H
#define P2180_VOICE_H

#include <stdbool.h>
#include <stdint.h>

/* Same order as the model's classes (voicecommandmodel.h). */
typedef enum {
    P2180_VC_UNLABELED = 0,
    P2180_VC_BACKGROUND,
    P2180_VC_FLASHLIGHT_ON,
    P2180_VC_WEATHER,
    P2180_VC_SOS,
    P2180_VC_UNKNOWN_SPEECH,
    P2180_VC_MUSIC,
    P2180_VC_SCAN,
    P2180_VC_LOCK_DEVICE,
    P2180_VC_TAKE_PICTURE,
    P2180_VC_PARADOX,
    P2180_VC_COUNT
} p2180_vc_t;

/* Tuning.
 * Wake-word mode: commands are accepted only within P2180_VOICE_WAKE_MS after
 * "Paradox" (SOS too), so speech and noise rarely trigger anything.
 * Scores are averaged over the last few predictions (~0.25 s apart). */
#ifndef P2180_VOICE_REQUIRE_WAKE
#define P2180_VOICE_REQUIRE_WAKE    1
#endif
#ifndef P2180_VOICE_WAKE_MS
#define P2180_VOICE_WAKE_MS         6000U   /* listening window after "Paradox"     */
#endif
#ifndef P2180_VOICE_THR_WAKE
#define P2180_VOICE_THR_WAKE        0.55f   /* averaged score for "Paradox"          */
#endif
#ifndef P2180_VOICE_THR_CMD
#define P2180_VOICE_THR_CMD         0.60f   /* averaged score for a command          */
#endif
#ifndef P2180_VOICE_THR_FLASH
#define P2180_VOICE_THR_FLASH       0.75f   /* the model's usual fallback guess      */
#endif
#ifndef P2180_VOICE_THR_SOS
#define P2180_VOICE_THR_SOS         0.30f
#endif
#ifndef P2180_VOICE_HITS
#define P2180_VOICE_HITS            2       /* averaged predictions in a row         */
#endif
#ifndef P2180_VOICE_AVG
#define P2180_VOICE_AVG             3       /* predictions averaged (~0.75 s)        */
#endif
/* PDM hardware gain. Must match the DEEPCRAFT "Microphone" sensor used to
 * record the training data (5 dB there = CY_PDM_PCM_SEL_GAIN_5DB here). */
#ifndef P2180_VOICE_PDM_GAIN
#define P2180_VOICE_PDM_GAIN        CY_PDM_PCM_SEL_GAIN_5DB
#endif
#ifndef P2180_VOICE_GAIN
#define P2180_VOICE_GAIN            1.0f    /* extra software gain (keep 1.0 to match DEEPCRAFT) */
#endif
/* Voice gate: predictions count only while the sound is this many times
 * louder (in energy) than the room's own noise, learned on the fly. */
#ifndef P2180_VOICE_VAD_RATIO
#define P2180_VOICE_VAD_RATIO       9.0f    /* 9x energy = 3x amplitude, ~ +10 dB    */
#endif
#ifndef P2180_VOICE_VAD_HOLD_MS
#define P2180_VOICE_VAD_HOLD_MS     1500U
#endif
/* Which PDM channel feeds the model: 0 = whichever is louder, or force 2 / 3
 * (the two channels are the board's two microphones). */
#ifndef P2180_VOICE_MIC_CH
#define P2180_VOICE_MIC_CH          2   /* left mic: what DEEPCRAFT records in mono */
#endif
#ifndef P2180_VOICE_DEBUG
#define P2180_VOICE_DEBUG           1       /* print scores and mic level            */
#endif

bool        p2180_voice_init(void);
/* Next recognised command, from the GUI task. false if none. */
bool        p2180_voice_event_get(p2180_vc_t *cmd);
const char *p2180_voice_name(p2180_vc_t c);

#endif
