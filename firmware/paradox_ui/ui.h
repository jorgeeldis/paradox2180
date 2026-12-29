/**
 * Paradox 2180 - user interface (LVGL v9.5)
 *
 * Public API used by the backend (firmware) or the PC simulator.
 * Every function here touches LVGL, so call them ONLY from the GUI task
 * (on the board: post an event to the GUI queue and call these from there).
 */
#ifndef PARADOX_UI_H
#define PARADOX_UI_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ---------- physical quick buttons ---------- */
typedef enum {
    UI_BTN_R = 0,   /* red   : take a photo            */
    UI_BTN_G,       /* green : flashlight on / off     */
    UI_BTN_B,       /* blue  : talk (voice command)    */
    UI_BTN_W,       /* white : back to the hub         */
} ui_btn_t;

#define UI_CAM_W 240   /* camera picture on the screen, already turned upright */
#define UI_CAM_H 240

/* ---------- start ---------- */
void ui_init(void);

/* ---------- system ---------- */
void ui_button_pressed(ui_btn_t b);
void ui_set_time(uint8_t hour, uint8_t minute);
void ui_set_battery(uint8_t percent, bool charging);
void ui_set_link(bool wifi_connected, bool bt_connected);

/* ---------- sensors and AI results ---------- */
void ui_env_update(float temp_c, float hum_pct, float press_hpa);
/* Live camera image. The buffer must stay unchanged while ui_scan_live() is false:
 * then it holds the picture the user is drawing on. */
void ui_scan_frame(const uint8_t *rgb565, uint16_t w, uint16_t h);
bool ui_scan_live(void);
void ui_photo_progress(int percent);   /* 0..99 sending, 100 arrived, -1 failed */
void ui_guard_pickup(void);     /* anti-theft model: device picked up   */
void ui_guard_bump(void);       /* anti-theft model: bump, ignored      */
void ui_fall_detected(void);    /* fall model: hard fall detected       */
void ui_voice_command(const char *text); /* keyword model result, e.g. "flashlight on" */
void ui_voice_wake(void);       /* keyword model heard the wake word: open the listening view */
void ui_voice_sos(void);        /* keyword model heard "SOS": start the SOS countdown        */
void ui_nav_step(float heading_deg, int8_t floor_delta); /* one step from the IMU */
void ui_nav_floor(int8_t delta);                          /* barometer: one floor up / down */
typedef enum { UI_CMP_NONE = 0, UI_CMP_UNCAL, UI_CMP_RUNNING, UI_CMP_FAIL, UI_CMP_OK } ui_compass_t;
void ui_nav_compass(ui_compass_t state, uint8_t percent, float heading_deg);

/* ---------- phone / PC link ---------- */
void ui_set_phone(bool connected, bool trusted, const char *code); /* code: shown so it can be typed on the phone */
void ui_journal_add(const char *text);                    /* a note sent from the phone */
uint8_t ui_journal_count(void);
bool ui_journal_get(uint8_t i, uint16_t *id, const char **text, const char **when, bool *voice, uint16_t *secs);

/* ---------- music (filled by the phone / PC link) ---------- */
void ui_music_set_playlist(const char *const *titles, uint8_t count);
void ui_music_now_playing(uint8_t index, const char *title, const char *artist, uint32_t duration_s);
void ui_music_state(bool playing, uint32_t position_s);

#ifdef __cplusplus
}
#endif
#endif
