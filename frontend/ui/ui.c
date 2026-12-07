/* Paradox 2180 - UI core: state, screen navigation and the public API */
#include "ui_internal.h"

ui_state_t ui_st;

const char *const UI_DET_NAMES[UI_DET_CLASS_COUNT] = { "TRASH", "CONTAMINANT", "HAZARD" };
static lv_color_t det_colors[UI_DET_CLASS_COUNT];
const lv_color_t *UI_DET_COLORS = det_colors;

/* climate limits, as changes from the start-up baseline
 * (the sensors sit inside a warm enclosure, so absolute values drift) */
#define ENV_T_WARN   5.0f   /* °C  */
#define ENV_T_DANGER 9.0f
#define ENV_H_WARN   20.0f  /* %   */
#define ENV_P_WARN   4.0f   /* hPa */
#define ENV_ALERT_COOLDOWN_MS 60000

#define HAZARD_SCORE      60   /* % */
#define HAZARD_COOLDOWN_MS 5000

typedef lv_obj_t *(*scr_fn_t)(void);
static const scr_fn_t SCREENS[SCR_COUNT] = {
    scr_hub_create, scr_scan_create, scr_light_create, scr_guard_create, scr_journal_create,
    scr_climate_create, scr_music_create, scr_nav_create, scr_chess_create, scr_settings_create,
};

static uint32_t env_alert_t, hazard_t;

/* ================= init and navigation ================= */

/* Controls get a click; plain panels, labels and the screen itself stay silent.
 * Custom tappable objects opt in with LV_OBJ_FLAG_USER_1. */
static void tap_cb(lv_event_t *e)
{
    lv_obj_t *o = lv_event_get_param(e);
    if (!o) return;
    if (lv_obj_has_class(o, &lv_button_class) || lv_obj_has_class(o, &lv_buttonmatrix_class) ||
        lv_obj_has_class(o, &lv_switch_class) || lv_obj_has_class(o, &lv_slider_class) ||
        lv_obj_has_class(o, &lv_checkbox_class) || lv_obj_has_flag(o, LV_OBJ_FLAG_USER_1))
        ui_sound(UI_SND_TAP);
}

void ui_init(void)
{
    memset(&ui_st, 0, sizeof ui_st);
    ui_st.flash_pct = 80;
    ui_st.battery = 100;
    ui_st.wifi_en = ui_st.bt_en = true;
    ui_st.backlight = 80;
    ui_st.volume = 70;
    ui_st.touch_snd = true;
    strcpy(ui_st.guard_code, "2180");

    det_colors[UI_DET_TRASH] = C_AMBER;
    det_colors[UI_DET_CONTAMINANT] = C_GLOW;
    det_colors[UI_DET_HAZARD] = C_RED;

    ui_theme_init(lv_display_get_default());
    lv_obj_set_style_bg_color(lv_layer_bottom(), C_BG, 0);

    ui_statusbar_create();
    ui_st.cur = SCR_COUNT;
    ui_go(SCR_HUB);
    ui_leds_refresh();
    ui_hal_volume(ui_st.volume);

    /* tap sound for every control, on every pointer device */
    for (lv_indev_t *i = lv_indev_get_next(NULL); i; i = lv_indev_get_next(i))
        if (lv_indev_get_type(i) == LV_INDEV_TYPE_POINTER) lv_indev_add_event_cb(i, tap_cb, LV_EVENT_PRESSED, NULL);
}

void ui_sound(ui_sound_t s)
{
    if ((s == UI_SND_TAP || s == UI_SND_KEY) && !ui_st.touch_snd) return;
    ui_hal_sound(s);
}

void ui_go(ui_scr_t s)
{
    if (s >= SCR_COUNT || s == ui_st.cur) return;
    if (ui_st.cur == SCR_SCAN) ui_hal_scan(false);
    ui_st.cur = s;
    lv_obj_t *scr = SCREENS[s]();
    lv_obj_set_style_bg_color(scr, C_BG, 0);
    lv_obj_set_style_bg_opa(scr, LV_OPA_COVER, 0);
    lv_screen_load_anim(scr, LV_SCREEN_LOAD_ANIM_NONE, 0, 0, true);
    if (s == SCR_SCAN) ui_hal_scan(true);
}

static void back_cb(lv_event_t *e) { (void)e; ui_go(SCR_HUB); }

/* A page = screen with a header (back button, title, accent line) and a body. */
lv_obj_t *ui_page(const char *title, lv_color_t accent, lv_obj_t **body)
{
    lv_obj_t *scr = lv_obj_create(NULL);
    lv_obj_remove_flag(scr, LV_OBJ_FLAG_SCROLLABLE);

    lv_obj_t *back = lv_button_create(scr);
    lv_obj_remove_style_all(back);
    lv_obj_set_size(back, 120, 40);
    lv_obj_set_pos(back, 12, UI_BAR_H + 6);
    lv_obj_add_event_cb(back, back_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_t *bl = ui_label(back, F_BODY, C_MUTED, LV_SYMBOL_LEFT "  HUB");
    lv_obj_align(bl, LV_ALIGN_LEFT_MID, 4, 0);

    lv_obj_t *t = ui_label(scr, F_TITLE, C_FG, title);
    lv_obj_align(t, LV_ALIGN_TOP_MID, 0, UI_BAR_H + 13);
    lv_obj_set_style_text_letter_space(t, 3, 0);

    lv_obj_t *ln = lv_obj_create(scr);
    lv_obj_remove_style_all(ln);
    lv_obj_set_size(ln, 120, 3);
    lv_obj_set_style_bg_color(ln, accent, 0);
    lv_obj_set_style_bg_opa(ln, LV_OPA_COVER, 0);
    lv_obj_set_style_radius(ln, 2, 0);
    lv_obj_align(ln, LV_ALIGN_TOP_MID, 0, UI_BAR_H + 46);

    lv_obj_t *b = lv_obj_create(scr);
    lv_obj_remove_style_all(b);
    lv_obj_set_pos(b, 0, UI_BODY_Y);
    lv_obj_set_size(b, UI_W, UI_BODY_H);
    lv_obj_remove_flag(b, LV_OBJ_FLAG_SCROLLABLE);
    *body = b;
    return scr;
}

/* ================= shared actions ================= */

void ui_leds_refresh(void)
{
    ui_led_state_t s = UI_LED_OK;
    if (ui_st.sos) s = UI_LED_SOS;
    else if (ui_st.alarm) s = UI_LED_ALARM;
    else if (ui_st.env_level == ENV_DANGER) s = UI_LED_DANGER;
    else if (ui_st.env_level == ENV_WARN) s = UI_LED_WARN;
    else if (ui_st.guard_armed) s = UI_LED_ARMED;
    ui_hal_leds(s);
}

void ui_flash_apply(void)
{
    ui_hal_flash_mode(ui_st.flash_mode);
    ui_hal_flash_set(ui_st.flash_on ? ui_st.flash_pct : 0);
    ui_statusbar_refresh();
    scr_light_refresh();
    scr_hub_refresh();
}

void ui_flash_toggle(void)
{
    ui_st.flash_on = !ui_st.flash_on;
    ui_flash_apply();
}

void ui_guard_set(bool armed)
{
    ui_st.guard_armed = armed;
    if (!armed) {
        ui_st.alarm = false;
        ui_hal_alarm(false);
    }
    ui_hal_guard_arm(armed);
    ui_sound(armed ? UI_SND_ARM : UI_SND_DISARM);
    ui_leds_refresh();
    ui_statusbar_refresh();
    scr_guard_refresh();
    scr_guard_log(armed ? "Armed" : "Disarmed");
}

/* ================= public API ================= */

void ui_button_pressed(ui_btn_t b)
{
    ui_ov_t ov = ui_overlay_current();
    ui_sound(UI_SND_KEY);
    switch (b) {
    case UI_BTN_R:
        if (ov >= OV_ARMED) return;
        ui_hal_take_photo();
        ui_photo_flash();
        break;
    case UI_BTN_G:
        if (ui_st.sos) return;          /* the flashlight is busy flashing SOS */
        ui_flash_toggle();
        break;
    case UI_BTN_B:
        if (ov >= OV_EDITOR) return;
        ui_ov_voice();
        break;
    case UI_BTN_W:
        if (ov >= OV_ARMED) return;     /* safety screens can't be skipped */
        if (ov != OV_NONE) ui_overlay_close();
        ui_go(SCR_HUB);
        break;
    }
}

void ui_set_time(uint8_t hour, uint8_t minute)
{
    if (hour == ui_st.hour && minute == ui_st.minute) return;
    ui_st.hour = hour;
    ui_st.minute = minute;
    ui_statusbar_refresh();
    scr_hub_refresh();
}

void ui_set_battery(uint8_t percent, bool charging)
{
    ui_st.battery = percent > 100 ? 100 : percent;
    ui_st.charging = charging;
    ui_statusbar_refresh();
    scr_hub_refresh();
}

void ui_set_link(bool wifi, bool bt)
{
    ui_st.wifi = wifi;
    ui_st.bt = bt;
    ui_statusbar_refresh();
}

static float fabs_f(float v) { return v < 0 ? -v : v; }

void ui_env_update(float t, float h, float p)
{
    ui_st.t = t; ui_st.h = h; ui_st.p = p;
    if (!ui_st.env_valid) {
        ui_st.env_valid = true;
        ui_st.bt0 = t; ui_st.bh0 = h; ui_st.bp0 = p;
    }
    float dt = t - ui_st.bt0, dh = h - ui_st.bh0, dp = p - ui_st.bp0;

    ui_env_level_t lvl = ENV_SAFE;
    if (fabs_f(dt) >= ENV_T_DANGER) lvl = ENV_DANGER;
    else if (fabs_f(dt) >= ENV_T_WARN || fabs_f(dh) >= ENV_H_WARN || fabs_f(dp) >= ENV_P_WARN) lvl = ENV_WARN;

    ui_env_level_t old = ui_st.env_level;
    ui_st.env_level = lvl;
    if (lvl != old) {
        ui_leds_refresh();
        ui_statusbar_refresh();
        uint32_t now = lv_tick_get();
        if (lvl > old && (env_alert_t == 0 || lv_tick_elaps(env_alert_t) > ENV_ALERT_COOLDOWN_MS || lvl == ENV_DANGER)) {
            env_alert_t = now ? now : 1;
            char msg[96];
            if (fabs_f(dt) >= ENV_T_WARN)
                snprintf(msg, sizeof msg, "Temperature %+.1f °C since start", (double)dt);
            else if (fabs_f(dh) >= ENV_H_WARN)
                snprintf(msg, sizeof msg, "Humidity %+.0f %% since start", (double)dh);
            else
                snprintf(msg, sizeof msg, "Pressure %+.1f hPa since start", (double)dp);
            ui_ov_env(lvl, msg);
        }
    }
    scr_climate_refresh();
    scr_hub_refresh();
}

void ui_scan_detections(const ui_det_t *d, uint8_t n, uint16_t infer_ms)
{
    const ui_det_t *worst = NULL;
    for (uint8_t i = 0; i < n; i++) {
        if (d[i].cls >= UI_DET_CLASS_COUNT) continue;
        if (d[i].cls == UI_DET_HAZARD && d[i].score >= HAZARD_SCORE && (!worst || d[i].score > worst->score))
            worst = &d[i];
    }
    if (worst && (hazard_t == 0 || lv_tick_elaps(hazard_t) > HAZARD_COOLDOWN_MS)) {
        hazard_t = lv_tick_get() ? lv_tick_get() : 1;
        for (uint8_t i = 0; i < n; i++)
            if (d[i].cls < UI_DET_CLASS_COUNT) ui_st.det_count[d[i].cls]++;
        char msg[64];
        snprintf(msg, sizeof msg, LV_SYMBOL_WARNING "  HAZARD AHEAD  /  %u%%", worst->score);
        ui_toast(msg, C_RED, 2500);
        ui_sound(UI_SND_ALERT);
        ui_hal_leds(UI_LED_HAZARD);
        lv_timer_t *t = lv_timer_create((lv_timer_cb_t)ui_leds_refresh, 2500, NULL);
        lv_timer_set_repeat_count(t, 1);
    }
    scr_scan_show(d, n, infer_ms);
}

void ui_scan_frame(const uint8_t *rgb565, uint16_t w, uint16_t h) { scr_scan_frame(rgb565, w, h); }

void ui_guard_pickup(void)
{
    if (!ui_st.guard_armed || ui_st.alarm) return;
    scr_guard_log("Picked up - code requested");
    ui_ov_keypad(KP_PICKUP);
}

void ui_guard_bump(void)
{
    if (ui_st.guard_armed) scr_guard_log("Bump ignored");
}

void ui_fall_detected(void)
{
    if (ui_st.sos) return;
    ui_ov_sos();
}

void ui_voice_command(const char *text) { ui_ov_voice_result(text); }

void ui_nav_step(float heading, int8_t floor_delta) { scr_nav_add_step(heading, floor_delta); }
