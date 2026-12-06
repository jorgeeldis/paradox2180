/* Paradox 2180 - climate: temperature, humidity and pressure watch */
#include "ui_internal.h"

#define HIST 60

typedef struct { lv_obj_t *arc, *val, *delta; } gauge_t;

static lv_obj_t *scr, *chart, *pill, *pill_lbl;
static lv_chart_series_t *ser;
static gauge_t g[3];
static int16_t hist[HIST];
static uint8_t hist_n;

static void deleted_cb(lv_event_t *e)
{
    if (lv_event_get_target_obj(e) == scr) { scr = chart = pill = pill_lbl = NULL; memset(g, 0, sizeof g); }
}

static gauge_t gauge(lv_obj_t *p, int32_t x, const char *name, lv_color_t c, int32_t min, int32_t max)
{
    gauge_t r;
    lv_obj_t *card = ui_card(p, x, 16, 248, 200);
    lv_obj_t *t = ui_tag(card, name, C_MUTED);
    lv_obj_align(t, LV_ALIGN_TOP_LEFT, 0, 0);
    r.arc = lv_arc_create(card);
    lv_obj_set_size(r.arc, 150, 150);
    lv_obj_align(r.arc, LV_ALIGN_BOTTOM_MID, 0, 10);
    lv_arc_set_range(r.arc, min, max);
    lv_arc_set_bg_angles(r.arc, 135, 45);
    lv_obj_remove_style(r.arc, NULL, LV_PART_KNOB);
    lv_obj_remove_flag(r.arc, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_arc_width(r.arc, 12, 0);
    lv_obj_set_style_arc_width(r.arc, 12, LV_PART_INDICATOR);
    lv_obj_set_style_arc_color(r.arc, C_PANEL2, 0);
    lv_obj_set_style_arc_color(r.arc, c, LV_PART_INDICATOR);
    r.val = ui_label(r.arc, F_TITLE, C_FG, "--");
    lv_obj_align(r.val, LV_ALIGN_CENTER, 0, -6);
    r.delta = ui_label(r.arc, F_SMALL, C_MUTED, "");
    lv_obj_align(r.delta, LV_ALIGN_CENTER, 0, 22);
    return r;
}

static void reset_cb(lv_event_t *e)
{
    (void)e;
    ui_st.env_valid = false;          /* next reading becomes the new baseline */
    ui_toast("Baseline reset", C_AMBER, 1500);
}

lv_obj_t *scr_climate_create(void)
{
    lv_obj_t *body;
    scr = ui_page("CLIMATE", C_AMBER, &body);
    lv_obj_add_event_cb(scr, deleted_cb, LV_EVENT_DELETE, NULL);

    g[0] = gauge(body, 16,  "TEMPERATURE", C_AMBER, 0, 50);
    g[1] = gauge(body, 276, "HUMIDITY",    C_CYAN,  0, 100);
    g[2] = gauge(body, 536, "PRESSURE",    C_VIOLET, 950, 1050);

    lv_obj_t *hc = ui_card(body, 16, 228, 560, 148);
    ui_tag(hc, "TEMPERATURE  /  LAST MINUTE", C_MUTED);
    chart = lv_chart_create(hc);
    lv_obj_set_size(chart, 530, 96);
    lv_obj_set_pos(chart, 0, 24);
    lv_chart_set_type(chart, LV_CHART_TYPE_LINE);
    lv_chart_set_point_count(chart, HIST);
    lv_chart_set_div_line_count(chart, 3, 0);
    lv_obj_set_style_bg_opa(chart, LV_OPA_TRANSP, 0);
    lv_obj_set_style_border_width(chart, 0, 0);
    lv_obj_set_style_line_color(chart, C_LINE, 0);
    lv_obj_set_style_size(chart, 0, 0, LV_PART_INDICATOR);
    lv_obj_set_style_line_width(chart, 3, LV_PART_ITEMS);
    ser = lv_chart_add_series(chart, C_AMBER, LV_CHART_AXIS_PRIMARY_Y);

    lv_obj_t *sc = ui_card(body, 592, 228, 192, 148);
    ui_tag(sc, "AREA STATUS", C_MUTED);
    pill = lv_obj_create(sc);
    lv_obj_remove_style_all(pill);
    lv_obj_set_size(pill, 164, 40);
    lv_obj_set_pos(pill, 0, 28);
    lv_obj_set_style_radius(pill, 20, 0);
    lv_obj_set_style_bg_opa(pill, LV_OPA_20, 0);
    lv_obj_set_style_border_width(pill, 2, 0);
    pill_lbl = ui_label(pill, F_MED, C_GLOW, "SAFE");
    lv_obj_center(pill_lbl);
    lv_obj_t *rb = ui_button(sc, "RESET BASELINE", C_LINE, 164, 40);
    lv_obj_set_style_text_font(lv_obj_get_child(rb, 0), F_SMALL, 0);
    lv_obj_set_pos(rb, 0, 80);
    lv_obj_add_event_cb(rb, reset_cb, LV_EVENT_CLICKED, NULL);

    scr_climate_refresh();
    return scr;
}

static void set_gauge(gauge_t *gg, float v, float base, const char *fmt, const char *dfmt)
{
    char s[24];
    lv_arc_set_value(gg->arc, (int32_t)v);
    snprintf(s, sizeof s, fmt, (double)v);
    lv_label_set_text(gg->val, s);
    snprintf(s, sizeof s, dfmt, (double)(v - base));
    lv_label_set_text(gg->delta, s);
}

void scr_climate_refresh(void)
{
    /* history is kept even while the screen is closed */
    static uint32_t last;
    if (ui_st.env_valid && lv_tick_elaps(last) >= 900) {
        last = lv_tick_get();
        if (hist_n < HIST) hist[hist_n++] = (int16_t)(ui_st.t * 10);
        else { memmove(hist, hist + 1, sizeof(int16_t) * (HIST - 1)); hist[HIST - 1] = (int16_t)(ui_st.t * 10); }
    }
    if (!scr || !ui_st.env_valid) return;

    set_gauge(&g[0], ui_st.t, ui_st.bt0, "%.1f °C", "%+.1f since start");
    set_gauge(&g[1], ui_st.h, ui_st.bh0, "%.0f %%", "%+.0f since start");
    set_gauge(&g[2], ui_st.p, ui_st.bp0, "%.0f hPa", "%+.1f since start");

    int16_t mn = 32767, mx = -32768;
    for (uint8_t i = 0; i < hist_n; i++) { if (hist[i] < mn) mn = hist[i]; if (hist[i] > mx) mx = hist[i]; }
    lv_chart_set_axis_range(chart, LV_CHART_AXIS_PRIMARY_Y, mn - 20, mx + 20);
    lv_chart_set_all_values(chart, ser, LV_CHART_POINT_NONE);
    for (uint8_t i = 0; i < hist_n; i++) lv_chart_set_series_value_by_id(chart, ser, (uint32_t)(HIST - hist_n + i), hist[i]);
    lv_chart_refresh(chart);

    const char *t = "SAFE";
    lv_color_t c = C_GLOW;
    if (ui_st.env_level == ENV_WARN) { t = "WARNING"; c = C_AMBER; }
    if (ui_st.env_level == ENV_DANGER) { t = "DANGER"; c = C_RED; }
    lv_label_set_text(pill_lbl, t);
    lv_obj_set_style_text_color(pill_lbl, c, 0);
    lv_obj_set_style_border_color(pill, c, 0);
    lv_obj_set_style_bg_color(pill, c, 0);
}
