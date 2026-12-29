#include "ui_internal.h"

lv_style_t st_card, st_btn, st_btn_pr, st_tag;

void ui_theme_init(lv_display_t *disp)
{
    lv_theme_t *th = lv_theme_default_init(disp, C_GLOW, C_CYAN, true, F_BODY);
    lv_display_set_theme(disp, th);

    lv_style_init(&st_card);
    lv_style_set_bg_color(&st_card, C_PANEL);
    lv_style_set_bg_opa(&st_card, LV_OPA_COVER);
    lv_style_set_border_color(&st_card, C_LINE);
    lv_style_set_border_width(&st_card, 1);
    lv_style_set_radius(&st_card, 14);
    lv_style_set_pad_all(&st_card, 14);
    lv_style_set_text_color(&st_card, C_FG);
    lv_style_set_shadow_width(&st_card, 0);

    lv_style_init(&st_btn);
    lv_style_set_bg_color(&st_btn, C_PANEL2);
    lv_style_set_bg_opa(&st_btn, LV_OPA_COVER);
    lv_style_set_border_width(&st_btn, 2);
    lv_style_set_border_color(&st_btn, C_LINE);
    lv_style_set_radius(&st_btn, 12);
    lv_style_set_text_color(&st_btn, C_FG);
    lv_style_set_text_font(&st_btn, F_BODY);
    lv_style_set_shadow_width(&st_btn, 0);

    lv_style_init(&st_btn_pr);
    lv_style_set_bg_color(&st_btn_pr, C_LINE);
    lv_style_set_translate_y(&st_btn_pr, 2);

    lv_style_init(&st_tag);
    lv_style_set_text_font(&st_tag, F_SMALL);
    lv_style_set_text_letter_space(&st_tag, 2);
    lv_style_set_text_color(&st_tag, C_MUTED);
}
