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

/* ---------- hazard detector classes (DEEPCRAFT vision model) ---------- */
typedef enum {
    UI_DET_TRASH = 0,
    UI_DET_CONTAMINANT,
    UI_DET_HAZARD,
    UI_DET_CLASS_COUNT
} ui_det_class_t;

/* One detection. Box coordinates are in camera-frame pixels. */
typedef struct {
    uint8_t  cls;      /* ui_det_class_t */
    uint8_t  score;    /* 0-100 % */
    int16_t  x, y, w, h;
} ui_det_t;

#define UI_CAM_W 320   /* camera frame size the boxes refer to */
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
void ui_scan_detections(const ui_det_t *dets, uint8_t count, uint16_t infer_ms);
void ui_scan_frame(const uint8_t *rgb565, uint16_t w, uint16_t h); /* live camera image (optional) */
void ui_guard_pickup(void);     /* anti-theft model: device picked up   */
void ui_guard_bump(void);       /* anti-theft model: bump, ignored      */
void ui_fall_detected(void);    /* fall model: hard fall detected       */
void ui_voice_command(const char *text); /* keyword model result, e.g. "flashlight on" */
void ui_nav_step(float heading_deg, int8_t floor_delta); /* one step from the IMU */

/* ---------- music (filled by the phone / PC link) ---------- */
void ui_music_set_playlist(const char *const *titles, uint8_t count);
void ui_music_now_playing(uint8_t index, const char *title, const char *artist, uint32_t duration_s);
void ui_music_state(bool playing, uint32_t position_s);

#ifdef __cplusplus
}
#endif
#endif
