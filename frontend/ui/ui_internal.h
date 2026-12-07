/* Paradox 2180 - shared between UI modules only (not part of the public API) */
#ifndef PARADOX_UI_INTERNAL_H
#define PARADOX_UI_INTERNAL_H

#include <stdio.h>
#include <string.h>
#include "lvgl.h"
#include "ui.h"
#include "ui_hal.h"
#include "ui_theme.h"

#define UI_W          800
#define UI_H          480
#define UI_BAR_H      36                      /* status bar          */
#define UI_HEAD_H     52                      /* page header         */
#define UI_BODY_Y     (UI_BAR_H + UI_HEAD_H)  /* page body top       */
#define UI_BODY_H     (UI_H - UI_BODY_Y)      /* 392                 */

typedef enum {
    SCR_HUB = 0, SCR_SCAN, SCR_LIGHT, SCR_GUARD, SCR_JOURNAL,
    SCR_CLIMATE, SCR_MUSIC, SCR_NAV, SCR_CHESS, SCR_SETTINGS, SCR_COUNT
} ui_scr_t;

typedef enum { ENV_SAFE = 0, ENV_WARN, ENV_DANGER } ui_env_level_t;

/* ---------- shared state ---------- */
typedef struct {
    ui_scr_t cur;

    /* flashlight */
    bool flash_on;
    uint8_t flash_pct;
    ui_flash_mode_t flash_mode;
    bool flash_auto;

    /* system */
    uint8_t battery;
    bool charging, wifi, bt, wifi_en, bt_en;
    uint8_t backlight, volume;
    bool touch_snd;         /* click on every tap */
    uint8_t hour, minute;

    /* safety */
    char guard_code[5];
    bool guard_armed, alarm, sos;
    ui_env_level_t env_level;

    /* environment */
    bool env_valid;
    float t, h, p;          /* latest  */
    float bt0, bh0, bp0;    /* baseline */

    /* scan counters */
    uint16_t det_count[UI_DET_CLASS_COUNT];
} ui_state_t;

extern ui_state_t ui_st;
extern const char *const UI_DET_NAMES[UI_DET_CLASS_COUNT];
extern const lv_color_t *UI_DET_COLORS;

/* ---------- navigation between screens ---------- */
void ui_go(ui_scr_t s);
void ui_sound(ui_sound_t s);    /* UI_SND_TAP / KEY obey the touch-sounds setting */
lv_obj_t *ui_page(const char *title, lv_color_t accent, lv_obj_t **body);

lv_obj_t *scr_hub_create(void);
lv_obj_t *scr_scan_create(void);
lv_obj_t *scr_light_create(void);
lv_obj_t *scr_guard_create(void);
lv_obj_t *scr_journal_create(void);
lv_obj_t *scr_climate_create(void);
lv_obj_t *scr_music_create(void);
lv_obj_t *scr_nav_create(void);
lv_obj_t *scr_chess_create(void);
lv_obj_t *scr_settings_create(void);

/* screen-specific refresh hooks (safe to call when the screen is closed) */
void scr_hub_refresh(void);
void scr_light_refresh(void);
void scr_guard_refresh(void);
void scr_guard_log(const char *event);
void scr_climate_refresh(void);
void scr_scan_show(const ui_det_t *d, uint8_t n, uint16_t ms);
void scr_scan_frame(const uint8_t *rgb565, uint16_t w, uint16_t h);
void scr_music_refresh(void);
void scr_nav_refresh(void);
void scr_nav_add_step(float heading, int8_t floor_delta);
bool scr_journal_add_voice(uint16_t seconds);
void scr_journal_add_text(const char *text);

/* ---------- status bar ---------- */
void ui_statusbar_create(void);
void ui_statusbar_refresh(void);

/* ---------- overlays (alerts, keypad, SOS, voice...) ---------- */
typedef enum {
    OV_NONE = 0,
    OV_VOICE = 1,
    OV_ENV = 2,
    OV_EDITOR = 3,     /* journal editor / voice memo recorder */
    OV_ARMED = 4,
    OV_KEYPAD = 5,
    OV_ALARM = 6,
    OV_SOS = 7,
} ui_ov_t;

typedef enum { KP_DISARM = 0, KP_PICKUP, KP_ALARM, KP_SET_CODE } ui_kp_mode_t;

ui_ov_t ui_overlay_current(void);
lv_obj_t *ui_overlay_open(ui_ov_t type, bool dim);  /* NULL if a higher-priority one is open */
void ui_overlay_close(void);

void ui_ov_voice(void);
void ui_ov_voice_result(const char *text);
void ui_ov_env(ui_env_level_t level, const char *detail);
void ui_ov_armed(void);
void ui_ov_keypad(ui_kp_mode_t mode);
void ui_ov_sos(void);
void ui_ov_editor(void);
void ui_ov_recorder(void);

void ui_toast(const char *text, lv_color_t color, uint32_t ms);
void ui_photo_flash(void);

/* actions shared by buttons, voice and screens */
void ui_flash_toggle(void);
void ui_flash_apply(void);
void ui_guard_set(bool armed);
void ui_leds_refresh(void);

/* ---------- small widgets ---------- */
typedef enum {
    ICON_SCAN = 0, ICON_LIGHT, ICON_GUARD, ICON_JOURNAL, ICON_CLIMATE,
    ICON_MUSIC, ICON_NAV, ICON_CHESS, ICON_SETTINGS, ICON_MIC, ICON_WARN,
} ui_icon_t;

lv_obj_t *ui_icon(lv_obj_t *parent, ui_icon_t id, int32_t size, lv_color_t color);
void ui_icon_set_color(lv_obj_t *icon, lv_color_t color);

lv_obj_t *ui_card(lv_obj_t *parent, int32_t x, int32_t y, int32_t w, int32_t h);
lv_obj_t *ui_label(lv_obj_t *parent, const lv_font_t *font, lv_color_t color, const char *text);
lv_obj_t *ui_button(lv_obj_t *parent, const char *text, lv_color_t accent, int32_t w, int32_t h);
lv_obj_t *ui_tag(lv_obj_t *parent, const char *text, lv_color_t color);

/* chess rules engine (ui/chess.c) */
#include "chess.h"

#endif
