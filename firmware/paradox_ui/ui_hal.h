/**
 * Paradox 2180 - what the UI asks the hardware / backend to do.
 *
 * The UI only calls these functions; it never touches pins directly.
 * The firmware implements them in backend/ (flashlight PWM, LEDs, speaker...),
 * and the PC simulator implements them in frontend/sim/sim_hal.c.
 */
#ifndef PARADOX_UI_HAL_H
#define PARADOX_UI_HAL_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum { UI_FLASH_STEADY = 0, UI_FLASH_STROBE, UI_FLASH_SOS } ui_flash_mode_t;

typedef enum {
    UI_LED_OK = 0,     /* idle colours          */
    UI_LED_LISTEN,     /* voice: listening      */
    UI_LED_HAZARD,     /* hazard detected       */
    UI_LED_WARN,       /* climate warning       */
    UI_LED_DANGER,     /* climate danger        */
    UI_LED_ARMED,      /* anti-theft armed      */
    UI_LED_ALARM,      /* anti-theft alarm      */
    UI_LED_SOS,        /* fall SOS              */
} ui_led_state_t;

typedef enum { UI_MUSIC_PLAY = 0, UI_MUSIC_PAUSE, UI_MUSIC_NEXT, UI_MUSIC_PREV, UI_MUSIC_SELECT } ui_music_cmd_t;

/* Short UI sounds. Keep this order in sync with syn_sfx_t (backend p2180_synth.h). */
typedef enum {
    UI_SND_TAP = 0,    /* touch on a control                 */
    UI_SND_KEY,        /* physical button                    */
    UI_SND_OK,         /* code accepted, saved, confirmed    */
    UI_SND_ERROR,      /* wrong code, not possible           */
    UI_SND_ARM,        /* guard armed                        */
    UI_SND_DISARM,     /* guard disarmed                     */
    UI_SND_PICKUP,     /* guard: picked up, code requested   */
    UI_SND_ALERT,      /* hazard / climate danger            */
    UI_SND_WARN,       /* climate warning                    */
    UI_SND_COUNT,      /* SOS countdown tick                 */
    UI_SND_LISTEN,     /* voice: listening                   */
    UI_SND_SHUTTER,    /* photo                              */
    UI_SND_BOOT,       /* start-up chime                     */
} ui_sound_t;

/* light and indicators */
void ui_hal_flash_set(uint8_t percent);           /* 0 = off */
void ui_hal_flash_mode(ui_flash_mode_t mode);
void ui_hal_flash_auto(bool enabled);             /* turn on by itself in darkness */
void ui_hal_leds(ui_led_state_t state);
void ui_hal_ring_color(uint32_t rgb);               /* steady ring color, 0xRRGGBB */
void ui_hal_backlight(uint8_t percent);

/* sound */
void ui_hal_volume(uint8_t percent);
void ui_hal_alarm(bool on);                       /* anti-theft siren */
void ui_hal_sound(ui_sound_t s);

/* camera and AI */
void ui_hal_scan(bool running);                   /* start / stop the live video */
/* Send the picture on the screen to the phone. 0 = started (ui_photo_progress() follows),
 * -1 = no phone connected, -2 = failed. shapes: JSON list of what was drawn. */
int  ui_hal_photo_send(const char *shapes, const char *when);
void ui_hal_voice_start(void);                    /* push-to-talk: listen for one command */

/* safety */
void ui_hal_guard_arm(bool armed);
void ui_hal_sos_send(bool active);                /* true: flash SOS + alert phone, false: cancel */

/* journal, navigation, music, link */
void ui_hal_voice_memo(bool recording);
void ui_hal_journal_saved(const char *text, bool voice, uint16_t seconds);
void ui_hal_nav_record(bool recording);           /* true: a new path starts here */
void ui_hal_nav_calibrate(void);                  /* compass: 20 s of turning     */
void ui_hal_nav_set_north(void);                  /* the top edge faces north now */
typedef enum { UI_NAV_IDLE = 0, UI_NAV_REC, UI_NAV_BACK } ui_nav_mode_t;
void ui_hal_nav_position(float x_m, float y_m, float heading, uint32_t steps, int16_t floors, ui_nav_mode_t mode);
void ui_hal_music(ui_music_cmd_t cmd, uint8_t index);
void ui_hal_radio(bool wifi, bool bt);
void ui_hal_sync(void);

#ifdef __cplusplus
}
#endif
#endif
