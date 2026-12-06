/* Paradox 2180 - flashlight control */
#include "ui_internal.h"

static lv_obj_t *scr, *pwr, *pwr_icon, *pwr_lbl, *slider, *l_pct, *modes, *sw_auto;

static void deleted_cb(lv_event_t *e)
{
    if (lv_event_get_target_obj(e) == scr) scr = pwr = pwr_icon = pwr_lbl = slider = l_pct = modes = sw_auto = NULL;
}

static void pwr_cb(lv_event_t *e) { (void)e; ui_flash_toggle(); }

static void slider_cb(lv_event_t *e)
{
    ui_st.flash_pct = (uint8_t)lv_slider_get_value(lv_event_get_target_obj(e));
    if (ui_st.flash_on) ui_hal_flash_set(ui_st.flash_pct);
    lv_label_set_text_fmt(l_pct, "%u%%", ui_st.flash_pct);
}

static void mode_cb(lv_event_t *e)
{
    lv_obj_t *m = lv_event_get_target_obj(e);
    ui_st.flash_mode = (ui_flash_mode_t)lv_buttonmatrix_get_selected_button(m);
    ui_flash_apply();
}

static void auto_cb(lv_event_t *e)
{
    ui_st.flash_auto = lv_obj_has_state(lv_event_get_target_obj(e), LV_STATE_CHECKED);
    ui_hal_flash_auto(ui_st.flash_auto);
}

static const char *const MODES[] = { "STEADY", "STROBE", "SOS", "" };

lv_obj_t *scr_light_create(void)
{
    lv_obj_t *body;
    scr = ui_page("FLASHLIGHT", C_FG, &body);
    lv_obj_add_event_cb(scr, deleted_cb, LV_EVENT_DELETE, NULL);

    /* big power button */
    pwr = lv_button_create(body);
    lv_obj_remove_style_all(pwr);
    lv_obj_set_size(pwr, 250, 250);
    lv_obj_set_pos(pwr, 90, 50);
    lv_obj_set_style_radius(pwr, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_bg_color(pwr, C_PANEL, 0);
    lv_obj_set_style_bg_opa(pwr, LV_OPA_COVER, 0);
    lv_obj_set_style_border_width(pwr, 4, 0);
    lv_obj_set_style_shadow_spread(pwr, 4, 0);
    lv_obj_add_style(pwr, &st_btn_pr, LV_STATE_PRESSED);
    lv_obj_add_event_cb(pwr, pwr_cb, LV_EVENT_CLICKED, NULL);
    pwr_icon = ui_icon(pwr, ICON_LIGHT, 110, C_FG);
    lv_obj_align(pwr_icon, LV_ALIGN_CENTER, 0, -18);
    pwr_lbl = ui_label(pwr, F_TITLE, C_FG, "OFF");
    lv_obj_set_style_text_letter_space(pwr_lbl, 4, 0);
    lv_obj_align(pwr_lbl, LV_ALIGN_CENTER, 0, 62);

    lv_obj_t *hint = ui_label(body, F_SMALL, C_MUTED, "Green button toggles the light anywhere");
    lv_obj_align(hint, LV_ALIGN_TOP_LEFT, 82, 330);

    /* controls */
    lv_obj_t *p = ui_card(body, 430, 24, 350, 340);
    ui_tag(p, "BRIGHTNESS", C_MUTED);
    l_pct = ui_label(p, F_BIG, C_FG, "");
    lv_obj_align(l_pct, LV_ALIGN_TOP_RIGHT, 0, -6);
    slider = lv_slider_create(p);
    lv_obj_set_size(slider, 300, 14);
    lv_obj_set_pos(slider, 8, 56);
    lv_slider_set_range(slider, 10, 100);
    lv_obj_set_style_bg_color(slider, C_PANEL2, 0);
    lv_obj_set_style_bg_color(slider, C_FG, LV_PART_INDICATOR);
    lv_obj_set_style_bg_color(slider, C_WHITE, LV_PART_KNOB);
    lv_obj_add_event_cb(slider, slider_cb, LV_EVENT_VALUE_CHANGED, NULL);

    lv_obj_t *mt = ui_tag(p, "MODE", C_MUTED);
    lv_obj_set_pos(mt, 0, 104);
    modes = lv_buttonmatrix_create(p);
    lv_buttonmatrix_set_map(modes, MODES);
    lv_buttonmatrix_set_button_ctrl_all(modes, LV_BUTTONMATRIX_CTRL_CHECKABLE);
    lv_buttonmatrix_set_one_checked(modes, true);
    lv_obj_set_size(modes, 318, 62);
    lv_obj_set_pos(modes, 0, 130);
    lv_obj_set_style_bg_opa(modes, LV_OPA_TRANSP, 0);
    lv_obj_set_style_border_width(modes, 0, 0);
    lv_obj_set_style_pad_all(modes, 0, 0);
    lv_obj_set_style_pad_gap(modes, 8, 0);
    lv_obj_set_style_bg_color(modes, C_PANEL2, LV_PART_ITEMS);
    lv_obj_set_style_bg_color(modes, C_GLOW, LV_PART_ITEMS | LV_STATE_CHECKED);
    lv_obj_set_style_text_color(modes, C_BG, LV_PART_ITEMS | LV_STATE_CHECKED);
    lv_obj_set_style_text_color(modes, C_FG, LV_PART_ITEMS);
    lv_obj_set_style_radius(modes, 10, LV_PART_ITEMS);
    lv_obj_add_event_cb(modes, mode_cb, LV_EVENT_VALUE_CHANGED, NULL);

    lv_obj_t *at = ui_label(p, F_BODY, C_FG, "Auto-on in darkness");
    lv_obj_set_pos(at, 0, 232);
    lv_obj_t *as = ui_label(p, F_SMALL, C_MUTED, "Camera senses the dark and\nturns the light on by itself");
    lv_obj_set_pos(as, 0, 258);
    sw_auto = lv_switch_create(p);
    lv_obj_align(sw_auto, LV_ALIGN_TOP_RIGHT, 0, 234);
    lv_obj_set_style_bg_color(sw_auto, C_GLOW, LV_PART_INDICATOR | LV_STATE_CHECKED);
    lv_obj_add_event_cb(sw_auto, auto_cb, LV_EVENT_VALUE_CHANGED, NULL);

    scr_light_refresh();
    return scr;
}

void scr_light_refresh(void)
{
    if (!scr) return;
    bool on = ui_st.flash_on;
    lv_color_t c = on ? lv_color_hex(0xFFF3C8) : C_LINE;
    lv_obj_set_style_border_color(pwr, c, 0);
    lv_obj_set_style_shadow_color(pwr, lv_color_hex(0xFFF3C8), 0);
    lv_obj_set_style_shadow_width(pwr, on ? 70 : 0, 0);
    lv_obj_set_style_shadow_opa(pwr, on ? LV_OPA_60 : LV_OPA_TRANSP, 0);
    lv_obj_set_style_bg_color(pwr, on ? lv_color_hex(0x2A2818) : C_PANEL, 0);
    ui_icon_set_color(pwr_icon, on ? lv_color_hex(0xFFF3C8) : C_MUTED);
    lv_label_set_text(pwr_lbl, on ? "ON" : "OFF");
    lv_obj_set_style_text_color(pwr_lbl, on ? lv_color_hex(0xFFF3C8) : C_MUTED, 0);

    lv_slider_set_value(slider, ui_st.flash_pct, LV_ANIM_OFF);
    lv_label_set_text_fmt(l_pct, "%u%%", ui_st.flash_pct);
    lv_buttonmatrix_set_button_ctrl(modes, (uint32_t)ui_st.flash_mode, LV_BUTTONMATRIX_CTRL_CHECKED);
    if (ui_st.flash_auto) lv_obj_add_state(sw_auto, LV_STATE_CHECKED);
    else lv_obj_remove_state(sw_auto, LV_STATE_CHECKED);
}
