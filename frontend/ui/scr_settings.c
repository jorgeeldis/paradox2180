/* Paradox 2180 - settings */
#include "ui_internal.h"

static lv_obj_t *scr;

static void deleted_cb(lv_event_t *e) { if (lv_event_get_target_obj(e) == scr) scr = NULL; }

static void bright_cb(lv_event_t *e)
{
    ui_st.backlight = (uint8_t)lv_slider_get_value(lv_event_get_target_obj(e));
    ui_hal_backlight(ui_st.backlight);
}

static void vol_cb(lv_event_t *e)
{
    ui_st.volume = (uint8_t)lv_slider_get_value(lv_event_get_target_obj(e));
    ui_hal_volume(ui_st.volume);
}

static void touch_cb(lv_event_t *e)
{
    ui_st.touch_snd = lv_obj_has_state(lv_event_get_target_obj(e), LV_STATE_CHECKED);
    if (ui_st.touch_snd) ui_sound(UI_SND_TAP);
}

static void radio_cb(lv_event_t *e)
{
    bool on = lv_obj_has_state(lv_event_get_target_obj(e), LV_STATE_CHECKED);
    if ((intptr_t)lv_event_get_user_data(e) == 0) ui_st.wifi_en = on;
    else ui_st.bt_en = on;
    ui_hal_radio(ui_st.wifi_en, ui_st.bt_en);
    ui_statusbar_refresh();
}

static void sync_cb(lv_event_t *e)
{
    (void)e;
    if (!ui_st.wifi && !ui_st.bt) { ui_toast("No phone or PC connected", C_AMBER, 1800); return; }
    ui_hal_sync();
    ui_toast(LV_SYMBOL_REFRESH "  Syncing journal and readings...", C_CYAN, 1800);
}

static void code_cb(lv_event_t *e) { (void)e; ui_ov_keypad(KP_SET_CODE); }

static lv_obj_t *slider(lv_obj_t *p, int32_t y, int32_t v, lv_color_t c, lv_event_cb_t cb)
{
    lv_obj_t *s = lv_slider_create(p);
    lv_obj_set_size(s, 300, 12);
    lv_obj_set_pos(s, 8, y);
    lv_slider_set_range(s, 10, 100);
    lv_slider_set_value(s, v, LV_ANIM_OFF);
    lv_obj_set_style_bg_color(s, C_PANEL2, 0);
    lv_obj_set_style_bg_color(s, c, LV_PART_INDICATOR);
    lv_obj_set_style_bg_color(s, C_WHITE, LV_PART_KNOB);
    lv_obj_add_event_cb(s, cb, LV_EVENT_VALUE_CHANGED, NULL);
    return s;
}

static void sw_row(lv_obj_t *p, int32_t y, const char *name, bool on, intptr_t id)
{
    lv_obj_t *l = ui_label(p, F_BODY, C_FG, name);
    lv_obj_set_pos(l, 0, y + 6);
    lv_obj_t *s = lv_switch_create(p);
    lv_obj_align(s, LV_ALIGN_TOP_RIGHT, 0, y);
    lv_obj_set_style_bg_color(s, C_CYAN, LV_PART_INDICATOR | LV_STATE_CHECKED);
    if (on) lv_obj_add_state(s, LV_STATE_CHECKED);
    lv_obj_add_event_cb(s, radio_cb, LV_EVENT_VALUE_CHANGED, (void *)id);
}

lv_obj_t *scr_settings_create(void)
{
    lv_obj_t *body;
    scr = ui_page("SETTINGS", C_FG, &body);
    lv_obj_add_event_cb(scr, deleted_cb, LV_EVENT_DELETE, NULL);

    lv_obj_t *a = ui_card(body, 16, 16, 376, 176);
    ui_tag(a, "SCREEN BRIGHTNESS", C_MUTED);
    slider(a, 36, ui_st.backlight, C_FG, bright_cb);
    lv_obj_t *vt = ui_tag(a, "SPEAKER VOLUME", C_MUTED);
    lv_obj_set_pos(vt, 0, 80);
    slider(a, 116, ui_st.volume, C_TEAL, vol_cb);
    lv_obj_t *tl = ui_label(a, F_SMALL, C_MUTED, "Touch sounds");
    lv_obj_align(tl, LV_ALIGN_TOP_RIGHT, -62, 82);
    lv_obj_t *ts = lv_switch_create(a);
    lv_obj_set_size(ts, 48, 26);
    lv_obj_align(ts, LV_ALIGN_TOP_RIGHT, 0, 76);
    lv_obj_set_style_bg_color(ts, C_TEAL, LV_PART_INDICATOR | LV_STATE_CHECKED);
    if (ui_st.touch_snd) lv_obj_add_state(ts, LV_STATE_CHECKED);
    lv_obj_add_event_cb(ts, touch_cb, LV_EVENT_VALUE_CHANGED, NULL);

    lv_obj_t *b = ui_card(body, 408, 16, 376, 176);
    ui_tag(b, "CONNECTIVITY", C_MUTED);
    sw_row(b, 28, LV_SYMBOL_WIFI "  Wi-Fi", ui_st.wifi_en, 0);
    sw_row(b, 72, LV_SYMBOL_BLUETOOTH "  Bluetooth", ui_st.bt_en, 1);
    lv_obj_t *sb = ui_button(b, LV_SYMBOL_REFRESH "  SYNC NOW", C_CYAN, 160, 40);
    lv_obj_align(sb, LV_ALIGN_BOTTOM_LEFT, 0, 0);
    lv_obj_add_event_cb(sb, sync_cb, LV_EVENT_CLICKED, NULL);

    lv_obj_t *c = ui_card(body, 16, 208, 376, 168);
    ui_tag(c, "SECURITY", C_MUTED);
    lv_obj_t *cl = ui_label(c, F_BODY, C_FG, "Anti-theft guard code");
    lv_obj_set_pos(cl, 0, 30);
    lv_obj_t *cs = ui_label(c, F_SMALL, C_MUTED, "4 digits, asked when Paradox is\npicked up while the guard is armed");
    lv_obj_set_pos(cs, 0, 56);
    lv_obj_t *cb = ui_button(c, "CHANGE CODE", C_CYAN, 170, 44);
    lv_obj_align(cb, LV_ALIGN_BOTTOM_LEFT, 0, 0);
    lv_obj_add_event_cb(cb, code_cb, LV_EVENT_CLICKED, NULL);

    lv_obj_t *d = ui_card(body, 408, 208, 376, 168);
    ui_tag(d, "ABOUT", C_MUTED);
    lv_obj_t *n = ui_label(d, F_TITLE, C_GLOW, "PARADOX 2180");
    lv_obj_set_pos(n, 0, 26);
    lv_obj_t *i = ui_label(d, F_SMALL, C_MUTED, "");
    lv_label_set_text_fmt(i, "Pocket AI companion for PSOC Edge City\n"
                             "PSOC Edge E84 AI Kit  /  DEEPCRAFT models\n"
                             "UI built with LVGL v%d.%d.%d", LVGL_VERSION_MAJOR, LVGL_VERSION_MINOR, LVGL_VERSION_PATCH);
    lv_obj_set_pos(i, 0, 64);
    return scr;
}
