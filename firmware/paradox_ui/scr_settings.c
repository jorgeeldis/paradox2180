/* Paradox 2180 - settings */
#include "ui_internal.h"

static lv_obj_t *scr, *l_code, *l_phone;

/* Colors of the LED ring. The first one matches P2180_RING_COLOR. */
static const uint32_t RING[] = {
    0x28FF5A, 0x28FFFF, 0x0050FF, 0x9020FF, 0xFF20A0, 0xFF0000, 0xFF7800, 0xFFFFFF
};
#define N_RING ((int)(sizeof RING / sizeof RING[0]))
static lv_obj_t *swatch[N_RING];

static void deleted_cb(lv_event_t *e) { if (lv_event_get_target_obj(e) == scr) scr = l_code = l_phone = NULL; }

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
    ui_st.bt_en = on;
    ui_hal_radio(false, on);
    ui_statusbar_refresh();
    scr_settings_refresh();
}

static void sync_cb(lv_event_t *e)
{
    (void)e;
    if (!ui_st.bt) { ui_toast("No phone or PC connected", C_AMBER, 1800); return; }
    ui_hal_sync();
    ui_toast(LV_SYMBOL_REFRESH "  Syncing journal and readings...", C_CYAN, 1800);
}

static void ring_mark(void)
{
    for (int i = 0; i < N_RING; i++) {
        bool on = i == ui_st.ring_color;
        lv_obj_set_style_border_color(swatch[i], on ? C_WHITE : C_LINE, 0);
        lv_obj_set_style_border_width(swatch[i], on ? 5 : 2, 0);
    }
}

static void ring_cb(lv_event_t *e)
{
    ui_st.ring_color = (uint8_t)(intptr_t)lv_event_get_user_data(e);
    ui_hal_ring_color(RING[ui_st.ring_color]);
    ring_mark();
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

static void sw_row(lv_obj_t *p, int32_t y, const char *name, bool on)
{
    lv_obj_t *l = ui_label(p, F_BODY, C_FG, name);
    lv_obj_set_pos(l, 0, y + 6);
    lv_obj_t *s = lv_switch_create(p);
    lv_obj_align(s, LV_ALIGN_TOP_RIGHT, 0, y);
    lv_obj_set_style_bg_color(s, C_CYAN, LV_PART_INDICATOR | LV_STATE_CHECKED);
    if (on) lv_obj_add_state(s, LV_STATE_CHECKED);
    lv_obj_add_event_cb(s, radio_cb, LV_EVENT_VALUE_CHANGED, NULL);
}

void scr_settings_refresh(void)
{
    if (!scr) return;
    if (!ui_st.bt_en)                lv_label_set_text(l_code, "Phone link is off");
    else if (!ui_st.phone_code[0])   lv_label_set_text(l_code, "Starting Bluetooth...");
    else lv_label_set_text_fmt(l_code, "Phone code   %.3s %.3s", ui_st.phone_code, ui_st.phone_code + 3);
    lv_label_set_text(l_phone, ui_st.bt ? "Connected" : ui_st.phone_near ? "Waiting for code" : "Not connected");
    lv_obj_set_style_text_color(l_phone, ui_st.bt ? C_GLOW : ui_st.phone_near ? C_AMBER : C_MUTED, 0);
}

lv_obj_t *scr_settings_create(void)
{
    lv_obj_t *body;
    scr = ui_page("SETTINGS", C_FG, &body);
    lv_obj_add_event_cb(scr, deleted_cb, LV_EVENT_DELETE, NULL);

    lv_obj_t *a = ui_card(body, 16, 16, 376, 176);
    ui_tag(a, "SCREEN BRIGHTNESS", C_MUTED);
    slider(a, 36, ui_st.backlight, C_FG, bright_cb);
    lv_obj_t *vt = ui_tag(a, "VOLUME", C_MUTED);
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
    ui_tag(b, "PHONE / PC LINK", C_MUTED);
    sw_row(b, 24, LV_SYMBOL_BLUETOOTH "  Bluetooth", ui_st.bt_en);
    l_code = ui_label(b, F_BODY, C_CYAN, "");
    lv_obj_set_pos(l_code, 0, 66);
    l_phone = ui_label(b, F_SMALL, C_MUTED, "");
    lv_obj_align(l_phone, LV_ALIGN_BOTTOM_RIGHT, 0, -10);
    lv_obj_t *sb = ui_button(b, LV_SYMBOL_REFRESH "  SYNC NOW", C_CYAN, 160, 40);
    lv_obj_align(sb, LV_ALIGN_BOTTOM_LEFT, 0, 0);
    lv_obj_add_event_cb(sb, sync_cb, LV_EVENT_CLICKED, NULL);

    lv_obj_t *r = ui_card(body, 16, 208, 376, 168);
    ui_tag(r, "LED RING COLOR", C_MUTED);
    for (int i = 0; i < N_RING; i++) {
        lv_obj_t *s = lv_obj_create(r);
        swatch[i] = s;
        lv_obj_remove_style_all(s);
        lv_obj_set_size(s, 74, 48);
        lv_obj_set_pos(s, (i % 4) * 88, 28 + (i / 4) * 58);
        lv_obj_set_style_radius(s, 10, 0);
        lv_obj_set_style_bg_opa(s, LV_OPA_COVER, 0);
        lv_obj_set_style_bg_color(s, lv_color_hex(RING[i]), 0);
        lv_obj_set_ext_click_area(s, 4);
        lv_obj_add_flag(s, LV_OBJ_FLAG_CLICKABLE);
        lv_obj_add_event_cb(s, ring_cb, LV_EVENT_CLICKED, (void *)(intptr_t)i);
    }
    ring_mark();

    lv_obj_t *c = ui_card(body, 408, 208, 376, 84);
    lv_obj_t *cl = ui_label(c, F_BODY, C_FG, "Anti-theft code");
    lv_obj_align(cl, LV_ALIGN_LEFT_MID, 0, 0);
    lv_obj_t *cb = ui_button(c, "CHANGE", C_CYAN, 130, 44);
    lv_obj_align(cb, LV_ALIGN_RIGHT_MID, 0, 0);
    lv_obj_add_event_cb(cb, code_cb, LV_EVENT_CLICKED, NULL);

    lv_obj_t *d = ui_card(body, 408, 304, 376, 72);
    lv_obj_t *n = ui_label(d, F_BODY, C_GLOW, "PARADOX 2180");
    lv_obj_align(n, LV_ALIGN_LEFT_MID, 0, 0);
    lv_obj_t *i = ui_label(d, F_SMALL, C_MUTED, "");
    lv_label_set_text_fmt(i, "PSOC Edge E84\nLVGL v%d.%d.%d", LVGL_VERSION_MAJOR, LVGL_VERSION_MINOR, LVGL_VERSION_PATCH);
    lv_obj_align(i, LV_ALIGN_RIGHT_MID, 0, 0);
    scr_settings_refresh();
    return scr;
}
