/* Paradox 2180 - anti-theft guard */
#include "ui_internal.h"

#define LOG_N 6

static lv_obj_t *scr, *icon, *l_state, *l_desc, *btn_arm, *log_lbl[LOG_N];
static char log_txt[LOG_N][48];

static void deleted_cb(lv_event_t *e)
{
    if (lv_event_get_target_obj(e) != scr) return;
    scr = icon = l_state = l_desc = btn_arm = NULL;
    memset(log_lbl, 0, sizeof log_lbl);
}

static void arm_cb(lv_event_t *e)
{
    (void)e;
    if (ui_st.guard_armed) {
        ui_ov_keypad(KP_DISARM);
    } else {
        ui_guard_set(true);
        ui_ov_armed();
    }
}

static void log_refresh(void)
{
    if (!scr) return;
    for (int i = 0; i < LOG_N; i++) {
        lv_label_set_text(log_lbl[i], log_txt[i][0] ? log_txt[i] : "");
        lv_obj_set_style_text_color(log_lbl[i], strstr(log_txt[i], "ALARM") ? C_RED : (i == 0 ? C_FG : C_MUTED), 0);
    }
}

void scr_guard_log(const char *event)
{
    for (int i = LOG_N - 1; i > 0; i--) strcpy(log_txt[i], log_txt[i - 1]);
    snprintf(log_txt[0], sizeof log_txt[0], "%02u:%02u  %s", ui_st.hour, ui_st.minute, event);
    log_refresh();
}

lv_obj_t *scr_guard_create(void)
{
    lv_obj_t *body;
    scr = ui_page("ANTI-THEFT GUARD", C_CYAN, &body);
    lv_obj_add_event_cb(scr, deleted_cb, LV_EVENT_DELETE, NULL);

    lv_obj_t *l = ui_card(body, 16, 16, 420, 360);
    icon = ui_icon(l, ICON_GUARD, 120, C_CYAN);
    lv_obj_align(icon, LV_ALIGN_TOP_LEFT, 0, 4);
    l_state = ui_label(l, F_BIG, C_CYAN, "");
    lv_obj_set_style_text_letter_space(l_state, 4, 0);
    lv_obj_align(l_state, LV_ALIGN_TOP_LEFT, 140, 30);
    l_desc = ui_label(l, F_BODY, C_MUTED, "");
    lv_obj_align(l_desc, LV_ALIGN_TOP_LEFT, 142, 78);

    lv_obj_t *how = ui_label(l, F_BODY, C_FG,
                             "Leave Paradox on a table and arm the guard.\n"
                             "The motion model tells a bump apart from a\n"
                             "pick-up. Picked up without the code? The\n"
                             "speaker and LEDs sound the alarm.");
    lv_obj_align(how, LV_ALIGN_TOP_LEFT, 0, 150);

    btn_arm = ui_button(l, "", C_CYAN, 388, 62);
    lv_obj_set_style_text_font(lv_obj_get_child(btn_arm, 0), F_MED, 0);
    lv_obj_align(btn_arm, LV_ALIGN_BOTTOM_MID, 0, 0);
    lv_obj_add_event_cb(btn_arm, arm_cb, LV_EVENT_CLICKED, NULL);

    lv_obj_t *r = ui_card(body, 452, 16, 332, 360);
    ui_tag(r, "MOTION MODEL", C_MUTED);
    lv_obj_t *cls = ui_label(r, F_BODY, C_FG, "still  /  bump  /  picked up");
    lv_obj_set_pos(cls, 0, 26);
    lv_obj_t *cpu = ui_label(r, F_SMALL, C_MUTED, "Cortex-M33 + NNLite  /  BMI270 IMU");
    lv_obj_set_pos(cpu, 0, 52);
    lv_obj_t *lt = ui_tag(r, "EVENTS", C_MUTED);
    lv_obj_set_pos(lt, 0, 96);
    for (int i = 0; i < LOG_N; i++) {
        log_lbl[i] = ui_label(r, F_BODY, C_MUTED, "");
        lv_obj_set_pos(log_lbl[i], 0, 124 + i * 32);
    }
    if (!log_txt[0][0]) lv_label_set_text(log_lbl[0], "No events yet");

    scr_guard_refresh();
    log_refresh();
    if (!log_txt[0][0]) lv_label_set_text(log_lbl[0], "No events yet");
    return scr;
}

void scr_guard_refresh(void)
{
    if (!scr) return;
    bool a = ui_st.guard_armed;
    lv_color_t c = ui_st.alarm ? C_RED : (a ? C_CYAN : C_MUTED);
    ui_icon_set_color(icon, c);
    lv_label_set_text(l_state, ui_st.alarm ? "ALARM" : (a ? "ARMED" : "DISARMED"));
    lv_obj_set_style_text_color(l_state, c, 0);
    lv_label_set_text(l_desc, a ? "Watching for a pick-up" : "Change the code in Settings");
    lv_label_set_text(lv_obj_get_child(btn_arm, 0), a ? "DISARM" : LV_SYMBOL_OK "  ARM GUARD");
}
