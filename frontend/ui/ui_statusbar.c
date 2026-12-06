/* Paradox 2180 - status bar, always on top of every screen */
#include "ui_internal.h"

static lv_obj_t *bar, *lbl_time, *chip, *chip_lbl, *lbl_icons, *lbl_batt;

void ui_statusbar_create(void)
{
    bar = lv_obj_create(lv_layer_top());
    lv_obj_remove_style_all(bar);
    lv_obj_set_size(bar, UI_W, UI_BAR_H);
    lv_obj_set_style_bg_color(bar, lv_color_hex(0x05080C), 0);
    lv_obj_set_style_bg_opa(bar, LV_OPA_COVER, 0);
    lv_obj_set_style_border_side(bar, LV_BORDER_SIDE_BOTTOM, 0);
    lv_obj_set_style_border_width(bar, 1, 0);
    lv_obj_set_style_border_color(bar, C_LINE, 0);
    lv_obj_remove_flag(bar, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_CLICKABLE);

    lv_obj_t *name = ui_label(bar, F_SMALL, C_GLOW, "PARADOX 2180");
    lv_obj_set_style_text_letter_space(name, 3, 0);
    lv_obj_align(name, LV_ALIGN_LEFT_MID, 14, 0);

    chip = lv_obj_create(bar);
    lv_obj_remove_style_all(chip);
    lv_obj_set_size(chip, LV_SIZE_CONTENT, 22);
    lv_obj_set_style_pad_hor(chip, 10, 0);
    lv_obj_set_style_radius(chip, 11, 0);
    lv_obj_set_style_border_width(chip, 1, 0);
    lv_obj_set_style_bg_opa(chip, LV_OPA_20, 0);
    lv_obj_align(chip, LV_ALIGN_LEFT_MID, 176, 0);
    chip_lbl = ui_label(chip, F_SMALL, C_GLOW, "NORMAL");
    lv_obj_set_style_text_letter_space(chip_lbl, 2, 0);
    lv_obj_center(chip_lbl);

    lbl_time = ui_label(bar, F_MED, C_FG, "--:--");
    lv_obj_align(lbl_time, LV_ALIGN_CENTER, 0, 0);

    lbl_batt = ui_label(bar, F_BODY, C_FG, "");
    lv_obj_align(lbl_batt, LV_ALIGN_RIGHT_MID, -14, 0);

    lbl_icons = ui_label(bar, F_BODY, C_MUTED, "");
    lv_obj_align_to(lbl_icons, lbl_batt, LV_ALIGN_OUT_LEFT_MID, -18, 0);

    ui_statusbar_refresh();
}

void ui_statusbar_refresh(void)
{
    if (!bar) return;

    lv_label_set_text_fmt(lbl_time, "%02u:%02u", ui_st.hour, ui_st.minute);

    const char *mode = "NORMAL";
    lv_color_t c = C_GLOW;
    if (ui_st.sos)                            { mode = "SOS";    c = C_RED; }
    else if (ui_st.alarm)                     { mode = "ALARM";  c = C_RED; }
    else if (ui_st.env_level == ENV_DANGER)   { mode = "DANGER"; c = C_RED; }
    else if (ui_st.env_level == ENV_WARN)     { mode = "ALERT";  c = C_AMBER; }
    else if (ui_st.guard_armed)               { mode = "ARMED";  c = C_CYAN; }
    lv_label_set_text(chip_lbl, mode);
    lv_obj_set_style_text_color(chip_lbl, c, 0);
    lv_obj_set_style_border_color(chip, c, 0);
    lv_obj_set_style_bg_color(chip, c, 0);

    const char *b = LV_SYMBOL_BATTERY_EMPTY;
    if (ui_st.battery > 85) b = LV_SYMBOL_BATTERY_FULL;
    else if (ui_st.battery > 60) b = LV_SYMBOL_BATTERY_3;
    else if (ui_st.battery > 35) b = LV_SYMBOL_BATTERY_2;
    else if (ui_st.battery > 12) b = LV_SYMBOL_BATTERY_1;
    lv_label_set_text_fmt(lbl_batt, "%s%s %u%%", ui_st.charging ? LV_SYMBOL_CHARGE " " : "", b, ui_st.battery);
    lv_obj_set_style_text_color(lbl_batt, ui_st.battery <= 15 && !ui_st.charging ? C_RED : C_FG, 0);

    char icons[48] = "";
    if (ui_st.flash_on) strcat(icons, LV_SYMBOL_EYE_OPEN "   ");
    if (ui_st.bt_en && ui_st.bt) strcat(icons, LV_SYMBOL_BLUETOOTH "   ");
    if (ui_st.wifi_en && ui_st.wifi) strcat(icons, LV_SYMBOL_WIFI);
    lv_label_set_text(lbl_icons, icons);
    lv_obj_align_to(lbl_icons, lbl_batt, LV_ALIGN_OUT_LEFT_MID, -18, 0);
}
