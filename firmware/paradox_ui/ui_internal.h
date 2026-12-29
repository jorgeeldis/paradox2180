/* Paradox 2180 - shared between UI modules only (not part of the public API) */
#ifndef PARADOX_UI_INTERNAL_H
#define PARADOX_UI_INTERNAL_H

#include <stdio.h>
#include <string.h>
#include "lvgl.h"
#include "ui.h"
#include "ui_hal.h"
#include "ui_theme.h"

/* Design grid. All positions and sizes in the UI code are in these units;
 * the macros below scale them to the physical panel (UI_PX_W x UI_PX_H). */
#define UI_W          800
#define UI_H          480
#define UI_BAR_H      36                      /* status bar          */
#define UI_HEAD_H     52                      /* page header         */
#define UI_BODY_Y     (UI_BAR_H + UI_HEAD_H)  /* page body top       */
#define UI_BODY_H     (UI_H - UI_BODY_Y)      /* 392                 */

/* ---------- design units -> panel pixels ----------
 * x and widths scale by UI_PX_W/UI_W, y and heights by UI_PX_H/UI_H, and
 * scalar sizes (radius, borders, padding, squares) by the height ratio so
 * circles stay round. LVGL special values (LV_SIZE_CONTENT, lv_pct(),
 * LV_RADIUS_CIRCLE) pass through unchanged. Values read back from LVGL
 * (lv_obj_get_coords in draw callbacks) are already panel pixels. */
static inline int32_t ui__scale(int32_t v, int32_t num, int32_t den)
{
    if (num == den || LV_COORD_IS_SPEC(v) || v >= 0x7FFF || v <= -0x7FFF) return v;
    int64_t t = (int64_t)v * num;
    return (int32_t)(t >= 0 ? (t + den / 2) / den : -((-t + den / 2) / den));
}
#define UI_SX(v)  ui__scale((int32_t)(v), UI_PX_W, UI_W)
#define UI_SY(v)  ui__scale((int32_t)(v), UI_PX_H, UI_H)
#define UI_S(v)   UI_SY(v)

static inline void ui__set_size(lv_obj_t *o, int32_t w, int32_t h)
{
    if (w == h) lv_obj_set_size(o, UI_S(w), UI_S(h));          /* squares and circles stay square */
    else        lv_obj_set_size(o, UI_SX(w), UI_SY(h));
}
#define lv_obj_set_size(o, w, h)            ui__set_size((o), (w), (h))
#define lv_obj_set_pos(o, x, y)             lv_obj_set_pos((o), UI_SX(x), UI_SY(y))
#define lv_obj_set_x(o, x)                  lv_obj_set_x((o), UI_SX(x))
#define lv_obj_set_y(o, y)                  lv_obj_set_y((o), UI_SY(y))
#define lv_obj_set_width(o, w)              lv_obj_set_width((o), UI_SX(w))
#define lv_obj_set_height(o, h)             lv_obj_set_height((o), UI_SY(h))
#define lv_obj_align(o, a, x, y)            lv_obj_align((o), (a), UI_SX(x), UI_SY(y))
#define lv_obj_align_to(o, b, a, x, y)      lv_obj_align_to((o), (b), (a), UI_SX(x), UI_SY(y))
#define lv_obj_set_style_radius(o, v, s)            lv_obj_set_style_radius((o), UI_S(v), (s))
#define lv_obj_set_style_border_width(o, v, s)      lv_obj_set_style_border_width((o), UI_S(v), (s))
#define lv_obj_set_style_outline_width(o, v, s)     lv_obj_set_style_outline_width((o), UI_S(v), (s))
#define lv_obj_set_style_outline_pad(o, v, s)       lv_obj_set_style_outline_pad((o), UI_S(v), (s))
#define lv_obj_set_style_shadow_width(o, v, s)      lv_obj_set_style_shadow_width((o), UI_S(v), (s))
#define lv_obj_set_style_shadow_spread(o, v, s)     lv_obj_set_style_shadow_spread((o), UI_S(v), (s))
#define lv_obj_set_style_line_width(o, v, s)        lv_obj_set_style_line_width((o), UI_S(v), (s))
#define lv_obj_set_style_arc_width(o, v, s)         lv_obj_set_style_arc_width((o), UI_S(v), (s))
#define lv_obj_set_style_pad_all(o, v, s)           lv_obj_set_style_pad_all((o), UI_S(v), (s))
#define lv_obj_set_style_pad_gap(o, v, s)           lv_obj_set_style_pad_gap((o), UI_S(v), (s))
#define lv_obj_set_style_pad_hor(o, v, s)           lv_obj_set_style_pad_hor((o), UI_SX(v), (s))
#define lv_obj_set_style_pad_ver(o, v, s)           lv_obj_set_style_pad_ver((o), UI_SY(v), (s))
#define lv_obj_set_style_text_letter_space(o, v, s) lv_obj_set_style_text_letter_space((o), UI_S(v), (s))
#define lv_obj_set_style_size(o, w, h, s)           lv_obj_set_style_size((o), UI_S(w), UI_S(h), (s))
#define lv_style_set_radius(st, v)                  lv_style_set_radius((st), UI_S(v))
#define lv_style_set_border_width(st, v)            lv_style_set_border_width((st), UI_S(v))
#define lv_style_set_shadow_width(st, v)            lv_style_set_shadow_width((st), UI_S(v))
#define lv_style_set_pad_all(st, v)                 lv_style_set_pad_all((st), UI_S(v))
#define lv_style_set_translate_y(st, v)             lv_style_set_translate_y((st), UI_SY(v))
#define lv_style_set_text_letter_space(st, v)       lv_style_set_text_letter_space((st), UI_S(v))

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
    bool charging, wifi, bt, wifi_en, bt_en;    /* bt: a trusted phone or PC is connected */
    bool phone_near;        /* connected, code not entered yet or trusted */
    char phone_code[8];
    uint8_t backlight, volume;
    uint8_t ring_color;     /* index into the colors in scr_settings.c */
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
} ui_state_t;

extern ui_state_t ui_st;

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
bool scr_scan_live(void);
void scr_scan_frame(const uint8_t *rgb565, uint16_t w, uint16_t h);
void scr_music_refresh(void);
void scr_nav_refresh(void);
void scr_nav_add_step(float heading, int8_t floor_delta);
void scr_nav_add_floor(int8_t delta);
void scr_nav_compass(ui_compass_t s, uint8_t percent, float heading);
void scr_settings_refresh(void);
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
void ui_photo_take(void);        /* opens the camera first if needed */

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
