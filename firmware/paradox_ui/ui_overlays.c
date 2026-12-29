/* Paradox 2180 - overlays: voice, climate alert, anti-theft, keypad, SOS, journal editor, toasts */
#include "ui_internal.h"



static lv_obj_t *ov;
static ui_ov_t ov_type;

/* ================= overlay manager ================= */

ui_ov_t ui_overlay_current(void) { return ov ? ov_type : OV_NONE; }

static void ov_deleted_cb(lv_event_t *e)
{
    if (lv_event_get_target_obj(e) == ov) { ov = NULL; ov_type = OV_NONE; }
}

lv_obj_t *ui_overlay_open(ui_ov_t type, bool dim)
{
    if (ov && type < ov_type) return NULL;     /* something more important is on screen */
    if (ov) lv_obj_delete(ov);
    ov = lv_obj_create(lv_layer_top());
    ov_type = type;
    lv_obj_remove_style_all(ov);
    lv_obj_set_pos(ov, 0, UI_BAR_H);
    lv_obj_set_size(ov, UI_W, UI_H - UI_BAR_H);
    lv_obj_set_style_bg_color(ov, C_BG, 0);
    lv_obj_set_style_bg_opa(ov, dim ? LV_OPA_90 : LV_OPA_COVER, 0);
    lv_obj_remove_flag(ov, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_flag(ov, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(ov, ov_deleted_cb, LV_EVENT_DELETE, NULL);
    return ov;
}

void ui_overlay_close(void)
{
    if (ov) lv_obj_delete(ov);
}

static void close_async(void *p) { (void)p; ui_overlay_close(); }
static void close_cb(lv_event_t *e) { (void)e; lv_async_call(close_async, NULL); }

/* Bottom sheet that leaves the screen above it visible. */
static lv_obj_t *sheet(lv_obj_t *o, lv_color_t accent)
{
    lv_obj_set_style_bg_opa(o, LV_OPA_TRANSP, 0);
    lv_obj_remove_flag(o, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_t *s = ui_card(o, 0, UI_H - UI_BAR_H - 170, UI_W, 170);
    lv_obj_set_style_radius(s, 0, 0);
    lv_obj_set_style_border_side(s, LV_BORDER_SIDE_TOP, 0);
    lv_obj_set_style_border_width(s, 3, 0);
    lv_obj_set_style_border_color(s, accent, 0);
    lv_obj_set_style_bg_color(s, lv_color_hex(0x0B1118), 0);
    lv_obj_add_flag(s, LV_OBJ_FLAG_CLICKABLE);
    return s;
}

/* animated level bars used by the voice and recorder sheets */
#define NBARS 24
static lv_obj_t *bars[NBARS];
static lv_timer_t *bars_tmr;
static bool bars_quiet;

static void bars_tick(lv_timer_t *t)
{
    (void)t;
    for (int i = 0; i < NBARS; i++) {
        if (!bars[i]) continue;
        int32_t h = bars_quiet ? 6 : 6 + (int32_t)lv_rand(0, 60) * (12 - LV_ABS(i - NBARS / 2)) / 12;
        lv_obj_set_height(bars[i], h);
    }
}

static void bars_create(lv_obj_t *parent, int32_t x, int32_t y, lv_color_t c)
{
    for (int i = 0; i < NBARS; i++) {
        bars[i] = lv_obj_create(parent);
        lv_obj_remove_style_all(bars[i]);
        lv_obj_set_style_bg_color(bars[i], c, 0);
        lv_obj_set_style_bg_opa(bars[i], LV_OPA_COVER, 0);
        lv_obj_set_style_radius(bars[i], 3, 0);
        lv_obj_set_size(bars[i], 6, 6);
        lv_obj_align(bars[i], LV_ALIGN_LEFT_MID, x + i * 11, y);
    }
    bars_quiet = false;
    bars_tmr = lv_timer_create(bars_tick, 70, NULL);
}

static void bars_delete(void)
{
    if (bars_tmr) lv_timer_delete(bars_tmr);
    bars_tmr = NULL;
    memset(bars, 0, sizeof bars);
}

/* ================= voice command ================= */

typedef enum {
    CMD_NONE, CMD_LIGHT_ON, CMD_LIGHT_OFF, CMD_PHOTO, CMD_SCAN, CMD_GUARD, CMD_HOME,
    CMD_MUSIC, CMD_JOURNAL, CMD_CLIMATE, CMD_NAV, CMD_CHESS,
} voice_cmd_t;

static lv_obj_t *v_title, *v_text;
static lv_timer_t *v_timeout;
static voice_cmd_t v_cmd;

static void voice_deleted_cb(lv_event_t *e)
{
    (void)e;
    if (v_timeout) lv_timer_delete(v_timeout);
    v_timeout = NULL;
    v_title = v_text = NULL;
    bars_delete();
    ui_leds_refresh();
}

static void voice_timeout_cb(lv_timer_t *t)
{
    (void)t;
    v_timeout = NULL;
    lv_async_call(close_async, NULL);
}

static void voice_run(void *p)
{
    (void)p;
    voice_cmd_t c = v_cmd;
    v_cmd = CMD_NONE;
    switch (c) {
    case CMD_LIGHT_ON:  ui_st.flash_on = true;  ui_flash_apply(); break;
    case CMD_LIGHT_OFF: ui_st.flash_on = false; ui_flash_apply(); break;
    case CMD_PHOTO:     ui_photo_take(); break;
    case CMD_SCAN:      ui_go(SCR_SCAN); break;
    case CMD_GUARD:     ui_guard_set(true); ui_ov_armed(); break;
    case CMD_HOME:      ui_go(SCR_HUB); break;
    case CMD_MUSIC:     ui_go(SCR_MUSIC); ui_hal_music(UI_MUSIC_PLAY, 0); break;
    case CMD_JOURNAL:   ui_go(SCR_JOURNAL); break;
    case CMD_CLIMATE:   ui_go(SCR_CLIMATE); break;
    case CMD_NAV:       ui_go(SCR_NAV); break;
    case CMD_CHESS:     ui_go(SCR_CHESS); break;
    default: break;
    }
}

static void voice_done_cb(lv_timer_t *t)
{
    (void)t;
    v_timeout = NULL;
    ui_overlay_close();
    lv_async_call(voice_run, NULL);
}

void ui_ov_voice(void)
{
    lv_obj_t *o = ui_overlay_open(OV_VOICE, false);
    if (!o) return;
    lv_obj_t *s = sheet(o, C_BTN_B);
    lv_obj_add_event_cb(o, voice_deleted_cb, LV_EVENT_DELETE, NULL);

    lv_obj_t *mic = ui_icon(s, ICON_MIC, 64, C_BTN_B);
    lv_obj_align(mic, LV_ALIGN_LEFT_MID, 20, 0);
    v_title = ui_label(s, F_SMALL, C_BTN_B, "LISTENING");
    lv_obj_set_style_text_letter_space(v_title, 3, 0);
    lv_obj_align(v_title, LV_ALIGN_TOP_LEFT, 110, 14);
    v_text = ui_label(s, F_TITLE, C_FG, "Say a command...");
    lv_obj_align(v_text, LV_ALIGN_TOP_LEFT, 110, 40);
    lv_obj_t *hint = ui_label(s, F_SMALL, C_MUTED, "\"flashlight on\"  /  \"take a picture\"  /  \"start scan\"  /  \"arm guard\"");
    lv_obj_align(hint, LV_ALIGN_BOTTOM_LEFT, 110, -6);
    bars_create(s, 500, -10, C_BTN_B);

    ui_hal_leds(UI_LED_LISTEN);
    ui_sound(UI_SND_LISTEN);
    ui_hal_voice_start();
    v_timeout = lv_timer_create(voice_timeout_cb, 6000, NULL);
    lv_timer_set_repeat_count(v_timeout, 1);
}

static bool has(const char *s, const char *w) { return strstr(s, w) != NULL; }

void ui_ov_voice_result(const char *text)
{
    if (ui_overlay_current() != OV_VOICE) ui_ov_voice();   /* wake word path */
    if (ui_overlay_current() != OV_VOICE || !v_text) return;

    char s[64];
    size_t i = 0;
    for (; text[i] && i < sizeof s - 1; i++) s[i] = (char)((text[i] >= 'A' && text[i] <= 'Z') ? text[i] + 32 : text[i]);
    s[i] = 0;

    voice_cmd_t c = CMD_NONE;
    if (has(s, "light") && has(s, "off"))                          c = CMD_LIGHT_OFF;
    else if (has(s, "light"))                                      c = CMD_LIGHT_ON;
    else if (has(s, "picture") || has(s, "photo"))                 c = CMD_PHOTO;
    else if (has(s, "scan"))                                       c = CMD_SCAN;
    else if (has(s, "guard") || has(s, "arm") || has(s, "lock"))  c = CMD_GUARD;
    else if (has(s, "home") || has(s, "hub"))                      c = CMD_HOME;
    else if (has(s, "music") || has(s, "play"))                    c = CMD_MUSIC;
    else if (has(s, "journal") || has(s, "note"))                  c = CMD_JOURNAL;
    else if (has(s, "climate") || has(s, "weather"))               c = CMD_CLIMATE;
    else if (has(s, "way back") || has(s, "navigat") || has(s, "return")) c = CMD_NAV;
    else if (has(s, "chess"))                                      c = CMD_CHESS;

    lv_label_set_text_fmt(v_text, "\"%s\"", text);
    lv_label_set_text(v_title, c == CMD_NONE ? "UNKNOWN COMMAND" : "GOT IT");
    lv_obj_set_style_text_color(v_title, c == CMD_NONE ? C_AMBER : C_GLOW, 0);
    bars_quiet = true;
    v_cmd = c;
    if (v_timeout) lv_timer_delete(v_timeout);
    v_timeout = lv_timer_create(voice_done_cb, 1300, NULL);
    lv_timer_set_repeat_count(v_timeout, 1);
}

/* ================= climate alert ================= */

static void env_view_cb(lv_event_t *e) { (void)e; ui_overlay_close(); ui_go(SCR_CLIMATE); }

void ui_ov_env(ui_env_level_t level, const char *detail)
{
    lv_obj_t *o = ui_overlay_open(OV_ENV, true);
    if (!o) return;
    ui_sound(level == ENV_DANGER ? UI_SND_ALERT : UI_SND_WARN);
    lv_color_t c = level == ENV_DANGER ? C_RED : C_AMBER;
    lv_obj_t *card = ui_card(o, 120, 50, 560, 320);
    lv_obj_set_style_border_color(card, c, 0);
    lv_obj_set_style_border_width(card, 3, 0);
    lv_obj_set_style_shadow_color(card, c, 0);
    lv_obj_set_style_shadow_width(card, 40, 0);
    lv_obj_set_style_shadow_opa(card, LV_OPA_40, 0);

    lv_obj_t *ic = ui_icon(card, ICON_CLIMATE, 80, c);
    lv_obj_align(ic, LV_ALIGN_TOP_LEFT, 6, 6);
    lv_obj_t *t = ui_label(card, F_TITLE, c, level == ENV_DANGER ? "DANGER ZONE" : "CLIMATE WARNING");
    lv_obj_set_style_text_letter_space(t, 3, 0);
    lv_obj_align(t, LV_ALIGN_TOP_LEFT, 104, 12);
    lv_obj_t *d = ui_label(card, F_MED, C_FG, detail);
    lv_obj_align(d, LV_ALIGN_TOP_LEFT, 104, 50);
    lv_obj_t *adv = ui_label(card, F_BODY, C_MUTED,
                             level == ENV_DANGER
                                 ? "The artificial climate is out of control here.\nLeave this area as fast as you can."
                                 : "Conditions are changing fast.\nThis part of the city may not be safe.");
    lv_obj_set_width(adv, 500);
    lv_obj_align(adv, LV_ALIGN_TOP_LEFT, 6, 120);

    lv_obj_t *b1 = ui_button(card, "DISMISS", C_LINE, 200, 56);
    lv_obj_align(b1, LV_ALIGN_BOTTOM_LEFT, 0, 0);
    lv_obj_add_event_cb(b1, close_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_t *b2 = ui_button(card, "VIEW CLIMATE", c, 220, 56);
    lv_obj_align(b2, LV_ALIGN_BOTTOM_RIGHT, 0, 0);
    lv_obj_add_event_cb(b2, env_view_cb, LV_EVENT_CLICKED, NULL);
}

/* ================= anti-theft: armed screen ================= */

static void opa_anim_cb(void *o, int32_t v) { lv_obj_set_style_opa(o, (lv_opa_t)v, 0); }

static void disarm_cb(lv_event_t *e) { (void)e; ui_ov_keypad(KP_DISARM); }

void ui_ov_armed(void)
{
    lv_obj_t *o = ui_overlay_open(OV_ARMED, false);
    if (!o) return;
    lv_obj_t *ic = ui_icon(o, ICON_GUARD, 150, C_CYAN);
    lv_obj_align(ic, LV_ALIGN_LEFT_MID, 110, -20);

    lv_anim_t a;
    lv_anim_init(&a);
    lv_anim_set_var(&a, ic);
    lv_anim_set_values(&a, LV_OPA_40, LV_OPA_COVER);
    lv_anim_set_duration(&a, 1400);
    lv_anim_set_reverse_duration(&a, 1400);
    lv_anim_set_repeat_count(&a, LV_ANIM_REPEAT_INFINITE);
    lv_anim_set_exec_cb(&a, opa_anim_cb);
    lv_anim_start(&a);

    lv_obj_t *t = ui_label(o, F_HUGE, C_CYAN, "ARMED");
    lv_obj_set_style_text_letter_space(t, 8, 0);
    lv_obj_align(t, LV_ALIGN_TOP_LEFT, 380, 110);
    lv_obj_t *d = ui_label(o, F_MED, C_FG, "Paradox is guarding itself.");
    lv_obj_align(d, LV_ALIGN_TOP_LEFT, 384, 180);
    lv_obj_t *d2 = ui_label(o, F_BODY, C_MUTED, "Pick it up without the code\nand the alarm goes off.");
    lv_obj_align(d2, LV_ALIGN_TOP_LEFT, 384, 214);

    lv_obj_t *b = ui_button(o, "DISARM", C_CYAN, 220, 60);
    lv_obj_align(b, LV_ALIGN_TOP_LEFT, 384, 290);
    lv_obj_add_event_cb(b, disarm_cb, LV_EVENT_CLICKED, NULL);
}

/* ================= anti-theft: keypad and alarm ================= */

#define PICKUP_TIMEOUT_MS 15000

static lv_obj_t *kp_dots[4], *kp_msg, *kp_bar, *kp_ov;
static lv_timer_t *kp_tmr, *kp_flash_tmr;
static ui_kp_mode_t kp_mode;
static char kp_buf[5];
static uint32_t kp_t0;
static bool kp_flash;

static void kp_dots_refresh(void)
{
    size_t n = strlen(kp_buf);
    for (size_t i = 0; i < 4; i++)
        lv_obj_set_style_bg_opa(kp_dots[i], i < n ? LV_OPA_COVER : LV_OPA_TRANSP, 0);
}

static void kp_deleted_cb(lv_event_t *e)
{
    (void)e;
    if (kp_tmr) lv_timer_delete(kp_tmr);
    if (kp_flash_tmr) lv_timer_delete(kp_flash_tmr);
    kp_tmr = kp_flash_tmr = NULL;
    kp_ov = kp_msg = kp_bar = NULL;
}

static void go_alarm(void *p) { (void)p; ui_ov_keypad(KP_ALARM); }
static void go_armed(void *p) { (void)p; ui_ov_armed(); }

static void kp_tick(lv_timer_t *t)
{
    (void)t;
    uint32_t el = lv_tick_elaps(kp_t0);
    if (kp_bar) lv_bar_set_value(kp_bar, el >= PICKUP_TIMEOUT_MS ? 0 : (int32_t)(PICKUP_TIMEOUT_MS - el), LV_ANIM_OFF);
    if (el >= PICKUP_TIMEOUT_MS) {
        lv_timer_delete(kp_tmr);
        kp_tmr = NULL;
        lv_async_call(go_alarm, NULL);
    }
}

static void kp_flash_tick(lv_timer_t *t)
{
    (void)t;
    kp_flash = !kp_flash;
    if (kp_ov) lv_obj_set_style_bg_color(kp_ov, kp_flash ? lv_color_hex(0x5A0B12) : lv_color_hex(0x1A0507), 0);
}

static void kp_ok(void)
{
    if (strlen(kp_buf) != 4) {
        ui_sound(UI_SND_ERROR);
        lv_label_set_text(kp_msg, "Enter 4 digits");
        return;
    }
    if (kp_mode == KP_SET_CODE) {
        strcpy(ui_st.guard_code, kp_buf);
        ui_sound(UI_SND_OK);
        ui_overlay_close();
        ui_toast(LV_SYMBOL_OK "  Guard code changed", C_GLOW, 2000);
        return;
    }
    if (strcmp(kp_buf, ui_st.guard_code) == 0) {
        ui_overlay_close();
        ui_guard_set(false);
        ui_toast(LV_SYMBOL_OK "  Disarmed", C_GLOW, 2000);
        return;
    }
    kp_buf[0] = 0;
    kp_dots_refresh();
    ui_sound(UI_SND_ERROR);
    lv_label_set_text(kp_msg, "Wrong code");
    lv_obj_set_style_text_color(kp_msg, C_RED, 0);
}

static void kp_ok_async(void *p) { (void)p; kp_ok(); }

static void kp_btn_cb(lv_event_t *e)
{
    lv_obj_t *m = lv_event_get_target_obj(e);
    const char *k = lv_buttonmatrix_get_button_text(m, lv_buttonmatrix_get_selected_button(m));
    if (!k) return;
    size_t n = strlen(kp_buf);
    if (strcmp(k, LV_SYMBOL_BACKSPACE) == 0) {
        if (n) kp_buf[n - 1] = 0;
    } else if (strcmp(k, LV_SYMBOL_OK) == 0) {
        lv_async_call(kp_ok_async, NULL);     /* may delete this keypad */
        return;
    } else if (n < 4) {
        kp_buf[n] = k[0];
        kp_buf[n + 1] = 0;
    }
    kp_dots_refresh();
    lv_label_set_text(kp_msg, "");
}

static void kp_cancel_cb(lv_event_t *e)
{
    (void)e;
    if (kp_mode == KP_DISARM) lv_async_call(go_armed, NULL);
    else lv_async_call(close_async, NULL);
}

static const char *const KP_MAP[] = {
    "1", "2", "3", "\n", "4", "5", "6", "\n", "7", "8", "9", "\n",
    LV_SYMBOL_BACKSPACE, "0", LV_SYMBOL_OK, ""
};

void ui_ov_keypad(ui_kp_mode_t mode)
{
    ui_ov_t type = mode == KP_ALARM ? OV_ALARM : OV_KEYPAD;
    lv_obj_t *o = ui_overlay_open(type, false);
    if (!o) return;
    kp_ov = o;
    kp_mode = mode;
    kp_buf[0] = 0;
    lv_obj_add_event_cb(o, kp_deleted_cb, LV_EVENT_DELETE, NULL);

    const char *title = "ENTER CODE", *sub = "Enter the guard code to disarm.";
    lv_color_t c = C_CYAN;
    if (mode == KP_PICKUP) { title = "WHO'S THERE?"; sub = "Paradox was picked up.\nEnter the code before time runs out."; c = C_AMBER; }
    if (mode == KP_ALARM)  { title = "ALARM";        sub = "Device compromised.\nEnter the code to stop the alarm."; c = C_RED; }
    if (mode == KP_SET_CODE) { title = "NEW CODE";   sub = "Choose a new 4-digit guard code."; c = C_GLOW; }

    lv_obj_t *t = ui_label(o, mode == KP_ALARM ? F_HUGE : F_BIG, c, title);
    lv_obj_set_style_text_letter_space(t, 4, 0);
    lv_obj_align(t, LV_ALIGN_TOP_LEFT, 60, 60);
    lv_obj_t *s = ui_label(o, F_BODY, C_FG, sub);
    lv_obj_align(s, LV_ALIGN_TOP_LEFT, 62, 130);

    for (int i = 0; i < 4; i++) {
        kp_dots[i] = lv_obj_create(o);
        lv_obj_remove_style_all(kp_dots[i]);
        lv_obj_set_size(kp_dots[i], 26, 26);
        lv_obj_set_style_radius(kp_dots[i], LV_RADIUS_CIRCLE, 0);
        lv_obj_set_style_border_width(kp_dots[i], 2, 0);
        lv_obj_set_style_border_color(kp_dots[i], c, 0);
        lv_obj_set_style_bg_color(kp_dots[i], c, 0);
        lv_obj_set_pos(kp_dots[i], 64 + i * 48, 200);
    }
    kp_dots_refresh();

    kp_msg = ui_label(o, F_BODY, C_RED, "");
    lv_obj_align(kp_msg, LV_ALIGN_TOP_LEFT, 62, 246);

    if (mode == KP_PICKUP) {
        kp_bar = lv_bar_create(o);
        lv_obj_set_size(kp_bar, 300, 10);
        lv_obj_set_pos(kp_bar, 62, 290);
        lv_bar_set_range(kp_bar, 0, PICKUP_TIMEOUT_MS);
        lv_bar_set_value(kp_bar, PICKUP_TIMEOUT_MS, LV_ANIM_OFF);
        lv_obj_set_style_bg_color(kp_bar, C_PANEL2, 0);
        lv_obj_set_style_bg_color(kp_bar, C_AMBER, LV_PART_INDICATOR);
        kp_t0 = lv_tick_get();
        kp_tmr = lv_timer_create(kp_tick, 50, NULL);
        ui_hal_leds(UI_LED_WARN);
        ui_sound(UI_SND_PICKUP);
    }
    if (mode == KP_ALARM) {
        ui_st.alarm = true;
        ui_hal_alarm(true);
        ui_leds_refresh();
        ui_statusbar_refresh();
        scr_guard_log("ALARM - device compromised");
        kp_flash_tmr = lv_timer_create(kp_flash_tick, 250, NULL);
    }
    if (mode == KP_DISARM || mode == KP_SET_CODE) {
        lv_obj_t *cb = ui_button(o, "CANCEL", C_LINE, 160, 52);
        lv_obj_set_pos(cb, 62, 330);
        lv_obj_add_event_cb(cb, kp_cancel_cb, LV_EVENT_CLICKED, NULL);
    }

    lv_obj_t *m = lv_buttonmatrix_create(o);
    lv_buttonmatrix_set_map(m, KP_MAP);
    lv_obj_set_size(m, 330, 400);
    lv_obj_align(m, LV_ALIGN_RIGHT_MID, -40, 0);
    lv_obj_set_style_bg_opa(m, LV_OPA_TRANSP, 0);
    lv_obj_set_style_border_width(m, 0, 0);
    lv_obj_set_style_pad_all(m, 0, 0);
    lv_obj_set_style_pad_gap(m, 12, 0);
    lv_obj_set_style_bg_color(m, C_PANEL2, LV_PART_ITEMS);
    lv_obj_set_style_border_color(m, c, LV_PART_ITEMS);
    lv_obj_set_style_border_width(m, 1, LV_PART_ITEMS);
    lv_obj_set_style_radius(m, 14, LV_PART_ITEMS);
    lv_obj_set_style_text_font(m, F_TITLE, LV_PART_ITEMS);
    lv_obj_set_style_text_color(m, C_FG, LV_PART_ITEMS);
    lv_obj_set_style_shadow_width(m, 0, LV_PART_ITEMS);
    lv_obj_add_event_cb(m, kp_btn_cb, LV_EVENT_VALUE_CHANGED, NULL);
}

/* ================= fall detection: SOS ================= */

#define SOS_COUNTDOWN_MS 10000

static lv_obj_t *sos_ov, *sos_num, *sos_arc;
static lv_timer_t *sos_tmr;
static uint32_t sos_t0;
static bool sos_pulse;
static bool sos_flash_was_on;

static void sos_deleted_cb(lv_event_t *e)
{
    (void)e;
    if (sos_tmr) lv_timer_delete(sos_tmr);
    sos_tmr = NULL;
    sos_ov = sos_num = sos_arc = NULL;
}

static void sos_ok_cb(lv_event_t *e)
{
    (void)e;
    bool was_active = ui_st.sos;
    ui_st.sos = false;
    if (was_active) {
        ui_hal_sos_send(false);
        ui_st.flash_mode = UI_FLASH_STEADY;
        ui_st.flash_on = sos_flash_was_on;
        ui_flash_apply();
    }
    ui_leds_refresh();
    ui_statusbar_refresh();
    lv_async_call(close_async, NULL);
    ui_toast(was_active ? "SOS cancelled" : LV_SYMBOL_OK "  Glad you're OK", C_GLOW, 2000);
}

static void sos_active_tick(lv_timer_t *t)
{
    (void)t;
    sos_pulse = !sos_pulse;
    if (sos_ov) lv_obj_set_style_bg_color(sos_ov, sos_pulse ? lv_color_hex(0x3A070C) : lv_color_hex(0x140306), 0);
}

static void sos_activate(void *p)
{
    (void)p;
    if (!sos_ov) return;
    ui_st.sos = true;
    sos_flash_was_on = ui_st.flash_on;
    ui_st.flash_mode = UI_FLASH_SOS;
    ui_st.flash_on = true;
    ui_flash_apply();
    ui_hal_sos_send(true);
    ui_leds_refresh();
    ui_statusbar_refresh();

    lv_obj_clean(sos_ov);
    sos_num = sos_arc = NULL;
    lv_obj_t *t = ui_label(sos_ov, F_HUGE, C_RED, "SOS ACTIVE");
    lv_obj_set_style_text_letter_space(t, 6, 0);
    lv_obj_align(t, LV_ALIGN_TOP_MID, 0, 70);
    lv_obj_t *m = ui_label(sos_ov, F_MED, C_FG, ui_st.bt ? "Flashing SOS in Morse code  /  Alert sent to your phone"
                                                                : "Flashing SOS in Morse code  /  No phone connected");
    lv_obj_align(m, LV_ALIGN_TOP_MID, 0, 150);
    /* S O S drawn as dots and dashes */
    static const uint8_t MORSE[] = { 1, 1, 1, 0, 3, 3, 3, 0, 1, 1, 1 };
    int32_t mx = 0;
    for (size_t k = 0; k < sizeof MORSE; k++) mx += MORSE[k] ? MORSE[k] * 16 + 14 : 24;
    mx = (UI_W - mx + 14) / 2;
    for (size_t k = 0; k < sizeof MORSE; k++) {
        if (!MORSE[k]) { mx += 24; continue; }
        lv_obj_t *m = lv_obj_create(sos_ov);
        lv_obj_remove_style_all(m);
        lv_obj_set_size(m, MORSE[k] * 16, 16);
        lv_obj_set_pos(m, mx, 214);
        lv_obj_set_style_radius(m, 8, 0);
        lv_obj_set_style_bg_color(m, C_RED, 0);
        lv_obj_set_style_bg_opa(m, LV_OPA_COVER, 0);
        lv_obj_set_style_shadow_color(m, C_RED, 0);
        lv_obj_set_style_shadow_width(m, 18, 0);
        mx += MORSE[k] * 16 + 14;
    }
    lv_obj_t *b = ui_button(sos_ov, "CANCEL SOS", C_GLOW, 280, 66);
    lv_obj_align(b, LV_ALIGN_BOTTOM_MID, 0, -50);
    lv_obj_add_event_cb(b, sos_ok_cb, LV_EVENT_CLICKED, NULL);
    sos_tmr = lv_timer_create(sos_active_tick, 400, NULL);
}

static uint32_t sos_last_sec;

static void sos_tick(lv_timer_t *t)
{
    (void)t;
    uint32_t el = lv_tick_elaps(sos_t0);
    uint32_t left = el >= SOS_COUNTDOWN_MS ? 0 : SOS_COUNTDOWN_MS - el;
    uint32_t sec = (left + 999) / 1000;
    if (sec != sos_last_sec && sec > 0) { sos_last_sec = sec; ui_sound(UI_SND_COUNT); }
    if (sos_num) lv_label_set_text_fmt(sos_num, "%u", (unsigned)sec);
    if (sos_arc) lv_arc_set_value(sos_arc, (int32_t)(left / 100));
    if (left == 0) {
        lv_timer_delete(sos_tmr);
        sos_tmr = NULL;
        lv_async_call(sos_activate, NULL);
    }
}

void ui_ov_sos(void)
{
    lv_obj_t *o = ui_overlay_open(OV_SOS, false);
    if (!o) return;
    sos_ov = o;
    lv_obj_set_style_bg_color(o, lv_color_hex(0x12070A), 0);
    lv_obj_add_event_cb(o, sos_deleted_cb, LV_EVENT_DELETE, NULL);

    lv_obj_t *t = ui_label(o, F_BIG, C_RED, "FALL DETECTED");
    lv_obj_set_style_text_letter_space(t, 4, 0);
    lv_obj_align(t, LV_ALIGN_TOP_LEFT, 60, 70);
    lv_obj_t *q = ui_label(o, F_TITLE, C_FG, "Are you OK?");
    lv_obj_align(q, LV_ALIGN_TOP_LEFT, 62, 130);
    lv_obj_t *d = ui_label(o, F_BODY, C_MUTED, ui_st.bt ? "If you don't answer, Paradox flashes SOS and alerts your phone."
                                                         : "If you don't answer, Paradox flashes SOS.");
    lv_obj_set_width(d, 380);
    lv_obj_align(d, LV_ALIGN_TOP_LEFT, 62, 172);

    lv_obj_t *b = ui_button(o, "I'M OK", C_GLOW, 260, 72);
    lv_obj_set_style_text_font(lv_obj_get_child(b, 0), F_TITLE, 0);
    lv_obj_align(b, LV_ALIGN_TOP_LEFT, 62, 260);
    lv_obj_add_event_cb(b, sos_ok_cb, LV_EVENT_CLICKED, NULL);

    sos_arc = lv_arc_create(o);
    lv_obj_set_size(sos_arc, 230, 230);
    lv_obj_align(sos_arc, LV_ALIGN_RIGHT_MID, -80, 0);
    lv_arc_set_bg_angles(sos_arc, 0, 360);
    lv_arc_set_rotation(sos_arc, 270);
    lv_arc_set_range(sos_arc, 0, SOS_COUNTDOWN_MS / 100);
    lv_arc_set_value(sos_arc, SOS_COUNTDOWN_MS / 100);
    lv_obj_remove_style(sos_arc, NULL, LV_PART_KNOB);
    lv_obj_remove_flag(sos_arc, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_arc_width(sos_arc, 14, 0);
    lv_obj_set_style_arc_width(sos_arc, 14, LV_PART_INDICATOR);
    lv_obj_set_style_arc_color(sos_arc, C_PANEL2, 0);
    lv_obj_set_style_arc_color(sos_arc, C_RED, LV_PART_INDICATOR);
    sos_num = ui_label(sos_arc, F_HUGE, C_FG, "10");
    lv_obj_center(sos_num);

    sos_t0 = lv_tick_get();
    sos_last_sec = 0;
    sos_tmr = lv_timer_create(sos_tick, 100, NULL);
    ui_hal_leds(UI_LED_SOS);
}

/* ================= journal: note editor ================= */

static lv_obj_t *ed_ta;

static void ed_deleted_cb(lv_event_t *e) { (void)e; ed_ta = NULL; }

static void ed_save_cb(lv_event_t *e)
{
    (void)e;
    if (ed_ta) {
        const char *txt = lv_textarea_get_text(ed_ta);
        if (txt && txt[0]) scr_journal_add_text(txt);
    }
    lv_async_call(close_async, NULL);
}

void ui_ov_editor(void)
{
    lv_obj_t *o = ui_overlay_open(OV_EDITOR, false);
    if (!o) return;
    lv_obj_add_event_cb(o, ed_deleted_cb, LV_EVENT_DELETE, NULL);

    lv_obj_t *t = ui_label(o, F_TITLE, C_FG, "NEW NOTE");
    lv_obj_set_style_text_letter_space(t, 3, 0);
    lv_obj_align(t, LV_ALIGN_TOP_LEFT, 20, 14);
    lv_obj_t *cancel = ui_button(o, "CANCEL", C_LINE, 130, 42);
    lv_obj_align(cancel, LV_ALIGN_TOP_RIGHT, -160, 6);
    lv_obj_add_event_cb(cancel, close_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_t *save = ui_button(o, LV_SYMBOL_SAVE "  SAVE", C_GLOW, 130, 42);
    lv_obj_align(save, LV_ALIGN_TOP_RIGHT, -16, 6);
    lv_obj_add_event_cb(save, ed_save_cb, LV_EVENT_CLICKED, NULL);

    ed_ta = lv_textarea_create(o);
    lv_obj_set_size(ed_ta, UI_W - 32, 150);
    lv_obj_set_pos(ed_ta, 16, 58);
    lv_textarea_set_placeholder_text(ed_ta, "What's happening in the city?");
    lv_textarea_set_max_length(ed_ta, 240);
    lv_obj_set_style_bg_color(ed_ta, C_PANEL, 0);
    lv_obj_set_style_border_color(ed_ta, C_LINE, 0);
    lv_obj_set_style_text_font(ed_ta, F_MED, 0);
    lv_obj_add_state(ed_ta, LV_STATE_FOCUSED);

    lv_obj_t *kb = lv_keyboard_create(o);
    lv_obj_set_size(kb, UI_W, 228);
    lv_obj_align(kb, LV_ALIGN_BOTTOM_MID, 0, 0);
    lv_keyboard_set_textarea(kb, ed_ta);
    lv_obj_set_style_bg_color(kb, lv_color_hex(0x0B1118), 0);
}

/* ================= journal: voice memo recorder ================= */

static lv_obj_t *rec_time;
static lv_timer_t *rec_tmr;
static uint32_t rec_t0;

static void rec_deleted_cb(lv_event_t *e)
{
    (void)e;
    if (rec_tmr) lv_timer_delete(rec_tmr);
    rec_tmr = NULL;
    rec_time = NULL;
    bars_delete();
}

static void rec_tick(lv_timer_t *t)
{
    (void)t;
    uint32_t s = lv_tick_elaps(rec_t0) / 1000;
    if (rec_time) lv_label_set_text_fmt(rec_time, "%u:%02u", (unsigned)(s / 60), (unsigned)(s % 60));
}

static void rec_stop_cb(lv_event_t *e)
{
    (void)e;
    uint16_t secs = (uint16_t)(lv_tick_elaps(rec_t0) / 1000);
    ui_hal_voice_memo(false);
    scr_journal_add_voice(secs ? secs : 1);
    lv_async_call(close_async, NULL);
}

void ui_ov_recorder(void)
{
    lv_obj_t *o = ui_overlay_open(OV_EDITOR, false);
    if (!o) return;
    lv_obj_t *s = sheet(o, C_RED);
    lv_obj_add_event_cb(o, rec_deleted_cb, LV_EVENT_DELETE, NULL);

    lv_obj_t *dot = lv_obj_create(s);
    lv_obj_remove_style_all(dot);
    lv_obj_set_size(dot, 18, 18);
    lv_obj_set_style_radius(dot, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_bg_color(dot, C_RED, 0);
    lv_obj_set_style_bg_opa(dot, LV_OPA_COVER, 0);
    lv_obj_align(dot, LV_ALIGN_TOP_LEFT, 20, 22);
    lv_obj_t *t = ui_label(s, F_SMALL, C_RED, "RECORDING VOICE MEMO");
    lv_obj_set_style_text_letter_space(t, 3, 0);
    lv_obj_align(t, LV_ALIGN_TOP_LEFT, 50, 22);
    rec_time = ui_label(s, F_HUGE, C_FG, "0:00");
    lv_obj_align(rec_time, LV_ALIGN_LEFT_MID, 20, 22);
    bars_create(s, 220, 10, C_RED);

    lv_obj_t *b = ui_button(s, LV_SYMBOL_STOP "  STOP", C_RED, 150, 56);
    lv_obj_align(b, LV_ALIGN_RIGHT_MID, -6, 0);
    lv_obj_add_event_cb(b, rec_stop_cb, LV_EVENT_CLICKED, NULL);

    rec_t0 = lv_tick_get();
    rec_tmr = lv_timer_create(rec_tick, 250, NULL);
    ui_hal_voice_memo(true);
}

/* ================= toast and photo flash ================= */

static lv_obj_t *toast;

static void toast_deleted_cb(lv_event_t *e)
{
    if (lv_event_get_target_obj(e) == toast) toast = NULL;
}

void ui_toast(const char *text, lv_color_t color, uint32_t ms)
{
    if (toast) lv_obj_delete(toast);
    toast = lv_obj_create(lv_layer_top());
    lv_obj_remove_style_all(toast);
    lv_obj_set_size(toast, LV_SIZE_CONTENT, 44);
    lv_obj_set_style_pad_hor(toast, 22, 0);
    lv_obj_set_style_radius(toast, 22, 0);
    lv_obj_set_style_bg_color(toast, lv_color_hex(0x0B1118), 0);
    lv_obj_set_style_bg_opa(toast, LV_OPA_COVER, 0);
    lv_obj_set_style_border_width(toast, 2, 0);
    lv_obj_set_style_border_color(toast, color, 0);
    lv_obj_set_style_shadow_color(toast, color, 0);
    lv_obj_set_style_shadow_width(toast, 24, 0);
    lv_obj_set_style_shadow_opa(toast, LV_OPA_40, 0);
    lv_obj_remove_flag(toast, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_t *l = ui_label(toast, F_BODY, C_FG, text);
    lv_obj_center(l);
    lv_obj_align(toast, LV_ALIGN_TOP_MID, 0, UI_BAR_H + 10);
    lv_obj_add_event_cb(toast, toast_deleted_cb, LV_EVENT_DELETE, NULL);
    lv_obj_delete_delayed(toast, ms);
}

static void flash_anim_cb(void *o, int32_t v) { lv_obj_set_style_bg_opa(o, (lv_opa_t)v, 0); }
static void flash_done_cb(lv_anim_t *a) { lv_obj_delete(a->var); }

void ui_photo_flash(void)
{
    ui_sound(UI_SND_SHUTTER);
    lv_obj_t *f = lv_obj_create(lv_layer_top());
    lv_obj_remove_style_all(f);
    lv_obj_set_size(f, UI_W, UI_H);
    lv_obj_set_style_bg_color(f, C_WHITE, 0);
    lv_obj_remove_flag(f, LV_OBJ_FLAG_CLICKABLE);
    lv_anim_t a;
    lv_anim_init(&a);
    lv_anim_set_var(&a, f);
    lv_anim_set_values(&a, 230, 0);
    lv_anim_set_duration(&a, 350);
    lv_anim_set_exec_cb(&a, flash_anim_cb);
    lv_anim_set_completed_cb(&a, flash_done_cb);
    lv_anim_start(&a);
}
