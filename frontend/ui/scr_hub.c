/* Paradox 2180 - hub: home screen with a tile for every function */
#include "ui_internal.h"

static lv_obj_t *scr, *l_time, *l_batt, *l_env, *l_mode, *l_light;

typedef struct { ui_icon_t icon; const char *name; ui_scr_t to; lv_color_t (*color)(void); } tile_t;

static lv_color_t col_cyan(void)   { return C_CYAN; }
static lv_color_t col_glow(void)   { return C_GLOW; }
static lv_color_t col_amber(void)  { return C_AMBER; }
static lv_color_t col_violet(void) { return C_VIOLET; }
static lv_color_t col_pink(void)   { return C_PINK; }
static lv_color_t col_white(void)  { return C_FG; }

static const tile_t TILES[] = {
    { ICON_SCAN,     "SCAN",     SCR_SCAN,     col_cyan   },
    { ICON_LIGHT,    "LIGHT",    SCR_LIGHT,    col_white  },
    { ICON_GUARD,    "GUARD",    SCR_GUARD,    col_cyan   },
    { ICON_JOURNAL,  "JOURNAL",  SCR_JOURNAL,  col_glow   },
    { ICON_CLIMATE,  "CLIMATE",  SCR_CLIMATE,  col_amber  },
    { ICON_MUSIC,    "MUSIC",    SCR_MUSIC,    col_pink   },
    { ICON_NAV,      "RETURN",   SCR_NAV,      col_glow   },
    { ICON_CHESS,    "CHESS",    SCR_CHESS,    col_violet },
    { ICON_SETTINGS, "SETTINGS", SCR_SETTINGS, col_white  },
};

static void tile_cb(lv_event_t *e)
{
    const tile_t *t = lv_event_get_user_data(e);
    ui_go(t->to);
}

static void deleted_cb(lv_event_t *e)
{
    if (lv_event_get_target_obj(e) == scr) scr = l_time = l_batt = l_env = l_mode = l_light = NULL;
}

static void legend_row(lv_obj_t *p, int y, lv_color_t c, const char *txt)
{
    lv_obj_t *d = lv_obj_create(p);
    lv_obj_remove_style_all(d);
    lv_obj_set_size(d, 12, 12);
    lv_obj_set_style_radius(d, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_bg_color(d, c, 0);
    lv_obj_set_style_bg_opa(d, LV_OPA_COVER, 0);
    lv_obj_set_pos(d, 0, y + 3);
    lv_obj_t *l = ui_label(p, F_SMALL, C_MUTED, txt);
    lv_obj_set_pos(l, 22, y);
}

lv_obj_t *scr_hub_create(void)
{
    scr = lv_obj_create(NULL);
    lv_obj_remove_flag(scr, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_event_cb(scr, deleted_cb, LV_EVENT_DELETE, NULL);

    /* ---- left: info panel ---- */
    lv_obj_t *info = ui_card(scr, 16, UI_BAR_H + 16, 248, UI_H - UI_BAR_H - 32);
    lv_obj_set_style_pad_all(info, 18, 0);

    ui_tag(info, "PSOC EDGE CITY", C_GLOW);
    l_time = ui_label(info, F_HUGE, C_FG, "--:--");
    lv_obj_set_pos(l_time, 0, 22);

    l_mode = ui_label(info, F_BODY, C_GLOW, "");
    lv_obj_set_pos(l_mode, 0, 86);

    lv_obj_t *sep = lv_obj_create(info);
    lv_obj_remove_style_all(sep);
    lv_obj_set_size(sep, 210, 1);
    lv_obj_set_style_bg_color(sep, C_LINE, 0);
    lv_obj_set_style_bg_opa(sep, LV_OPA_COVER, 0);
    lv_obj_set_pos(sep, 0, 120);

    l_env = ui_label(info, F_BODY, C_FG, "");
    lv_obj_set_pos(l_env, 0, 134);
    l_batt = ui_label(info, F_BODY, C_FG, "");
    lv_obj_set_pos(l_batt, 0, 186);
    l_light = ui_label(info, F_BODY, C_FG, "");
    lv_obj_set_pos(l_light, 0, 212);

    lv_obj_t *leg = lv_obj_create(info);
    lv_obj_remove_style_all(leg);
    lv_obj_set_size(leg, 210, 100);
    lv_obj_set_pos(leg, 0, 270);
    legend_row(leg, 0,  C_BTN_R, "R  take a photo");
    legend_row(leg, 24, C_BTN_G, "G  flashlight");
    legend_row(leg, 48, C_BTN_B, "B  talk to Paradox");
    legend_row(leg, 72, C_BTN_W, "W  back to hub");

    /* ---- right: tiles ---- */
    const int32_t tw = 160, th = 128, gap = 12, x0 = 280, y0 = UI_BAR_H + 16;
    for (size_t i = 0; i < sizeof TILES / sizeof *TILES; i++) {
        const tile_t *t = &TILES[i];
        lv_color_t c = t->color();
        lv_obj_t *b = lv_button_create(scr);
        lv_obj_remove_style_all(b);
        lv_obj_add_style(b, &st_card, 0);
        lv_obj_add_style(b, &st_btn_pr, LV_STATE_PRESSED);
        lv_obj_set_style_border_color(b, c, LV_STATE_PRESSED);
        lv_obj_set_style_border_width(b, 2, LV_STATE_PRESSED);
        lv_obj_set_size(b, tw, th);
        lv_obj_set_pos(b, x0 + (int32_t)(i % 3) * (tw + gap), y0 + (int32_t)(i / 3) * (th + gap));
        lv_obj_add_event_cb(b, tile_cb, LV_EVENT_CLICKED, (void *)t);

        lv_obj_t *ic = ui_icon(b, t->icon, 52, c);
        lv_obj_align(ic, LV_ALIGN_TOP_MID, 0, 4);
        lv_obj_t *l = ui_label(b, F_BODY, C_FG, t->name);
        lv_obj_set_style_text_letter_space(l, 2, 0);
        lv_obj_align(l, LV_ALIGN_BOTTOM_MID, 0, 0);
    }

    scr_hub_refresh();
    return scr;
}

void scr_hub_refresh(void)
{
    if (!scr) return;
    lv_label_set_text_fmt(l_time, "%02u:%02u", ui_st.hour, ui_st.minute);

    const char *mode = "All systems normal";
    lv_color_t c = C_GLOW;
    if (ui_st.sos) { mode = "SOS active"; c = C_RED; }
    else if (ui_st.alarm) { mode = "Alarm!"; c = C_RED; }
    else if (ui_st.env_level == ENV_DANGER) { mode = "Climate danger"; c = C_RED; }
    else if (ui_st.env_level == ENV_WARN) { mode = "Climate warning"; c = C_AMBER; }
    else if (ui_st.guard_armed) { mode = "Guard armed"; c = C_CYAN; }
    lv_label_set_text_fmt(l_mode, LV_SYMBOL_BULLET " %s", mode);
    lv_obj_set_style_text_color(l_mode, c, 0);

    if (ui_st.env_valid)
        lv_label_set_text_fmt(l_env, "%.1f °C   %.0f %%\n%.0f hPa", (double)ui_st.t, (double)ui_st.h, (double)ui_st.p);
    else
        lv_label_set_text(l_env, "Climate: waiting...");

    lv_label_set_text_fmt(l_batt, "%s Battery %u%%", ui_st.charging ? LV_SYMBOL_CHARGE : LV_SYMBOL_BATTERY_FULL, ui_st.battery);
    lv_label_set_text_fmt(l_light, LV_SYMBOL_EYE_OPEN " Light %s", ui_st.flash_on ? "ON" : "off");
    lv_obj_set_style_text_color(l_light, ui_st.flash_on ? C_GLOW : C_MUTED, 0);
}
