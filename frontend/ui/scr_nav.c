/* Paradox 2180 - breadcrumb navigation: record your path, then find the way back (no GPS) */
#include "ui_internal.h"
#include <math.h>

#define MAX_PTS 600
#define STEP_M  0.7f

static float px[MAX_PTS], py[MAX_PTS];  /* metres, start at (0,0), +y = north */
static uint16_t n_pts;
static uint32_t steps;
static int16_t floors;
static float heading;
static bool recording, guiding;

static lv_obj_t *scr, *map, *l_steps, *l_dist, *l_floor, *l_head, *btn_rec, *btn_back, *arrow, *l_back;

static void deleted_cb(lv_event_t *e)
{
    if (lv_event_get_target_obj(e) == scr) scr = map = l_steps = l_dist = l_floor = l_head = btn_rec = btn_back = arrow = l_back = NULL;
}

static float dist_home(void) { return n_pts ? sqrtf(px[n_pts - 1] * px[n_pts - 1] + py[n_pts - 1] * py[n_pts - 1]) : 0; }

/* bearing from the current position back to the start, relative to where you face */
static float back_angle(void)
{
    if (!n_pts) return 0;
    float b = atan2f(-px[n_pts - 1], -py[n_pts - 1]) * 57.2958f;   /* 0 = north, clockwise */
    float rel = b - heading;
    while (rel < 0) rel += 360;
    while (rel >= 360) rel -= 360;
    return rel;
}

static void map_draw_cb(lv_event_t *e)
{
    lv_obj_t *o = lv_event_get_target_obj(e);
    lv_layer_t *layer = lv_event_get_layer(e);
    lv_area_t a;
    lv_obj_get_coords(o, &a);
    int32_t cx = (a.x1 + a.x2) / 2, cy = (a.y1 + a.y2) / 2;

    /* scale to fit the whole path */
    float ext = 10;
    for (uint16_t i = 0; i < n_pts; i++) {
        if (fabsf(px[i]) > ext) ext = fabsf(px[i]);
        if (fabsf(py[i]) > ext) ext = fabsf(py[i]);
    }
    float s = (lv_area_get_height(&a) / 2 - UI_S(30)) / ext;

    lv_draw_line_dsc_t d;
    lv_draw_line_dsc_init(&d);
    d.color = C_GLOW;
    d.opa = LV_OPA_10;
    d.width = 1;
    for (int32_t x = a.x1; x <= a.x2; x += UI_S(30)) { d.p1.x = x; d.p1.y = a.y1; d.p2.x = x; d.p2.y = a.y2; lv_draw_line(layer, &d); }
    for (int32_t y = a.y1; y <= a.y2; y += UI_S(30)) { d.p1.x = a.x1; d.p1.y = y; d.p2.x = a.x2; d.p2.y = y; lv_draw_line(layer, &d); }

    d.opa = LV_OPA_COVER;
    d.width = UI_S(4);
    d.round_start = d.round_end = 1;
    d.color = guiding ? C_AMBER : C_GLOW;
    for (uint16_t i = 1; i < n_pts; i++) {
        d.p1.x = cx + (int32_t)(px[i - 1] * s); d.p1.y = cy - (int32_t)(py[i - 1] * s);
        d.p2.x = cx + (int32_t)(px[i] * s);     d.p2.y = cy - (int32_t)(py[i] * s);
        lv_draw_line(layer, &d);
    }

    /* start marker */
    lv_draw_arc_dsc_t ad;
    lv_draw_arc_dsc_init(&ad);
    ad.color = C_GLOW;
    ad.width = UI_S(3);
    ad.center.x = cx; ad.center.y = cy;
    ad.radius = (uint16_t)UI_S(12);
    ad.start_angle = 0; ad.end_angle = 360;
    lv_draw_arc(layer, &ad);

    /* current position, pointing where you face */
    if (n_pts) {
        int32_t x = cx + (int32_t)(px[n_pts - 1] * s), y = cy - (int32_t)(py[n_pts - 1] * s);
        float r = (heading - 90) / 57.2958f;
        lv_draw_triangle_dsc_t td;
        lv_draw_triangle_dsc_init(&td);
        td.color = C_CYAN;
        const float l1 = (float)UI_S(16), l2 = (float)UI_S(10);
        td.p[0].x = x + (int32_t)(l1 * cosf(r));        td.p[0].y = y + (int32_t)(l1 * sinf(r));
        td.p[1].x = x + (int32_t)(l2 * cosf(r + 2.4f)); td.p[1].y = y + (int32_t)(l2 * sinf(r + 2.4f));
        td.p[2].x = x + (int32_t)(l2 * cosf(r - 2.4f)); td.p[2].y = y + (int32_t)(l2 * sinf(r - 2.4f));
        lv_draw_triangle(layer, &td);
    }
}

static void arrow_draw_cb(lv_event_t *e)
{
    lv_obj_t *o = lv_event_get_target_obj(e);
    lv_area_t a;
    lv_obj_get_coords(o, &a);
    int32_t cx = (a.x1 + a.x2) / 2, cy = (a.y1 + a.y2) / 2;
    float r = (back_angle() - 90) / 57.2958f;
    lv_draw_triangle_dsc_t td;
    lv_draw_triangle_dsc_init(&td);
    td.color = C_AMBER;
    const float l1 = (float)UI_S(44), l2 = (float)UI_S(30);
    td.p[0].x = cx + (int32_t)(l1 * cosf(r));        td.p[0].y = cy + (int32_t)(l1 * sinf(r));
    td.p[1].x = cx + (int32_t)(l2 * cosf(r + 2.5f)); td.p[1].y = cy + (int32_t)(l2 * sinf(r + 2.5f));
    td.p[2].x = cx + (int32_t)(l2 * cosf(r - 2.5f)); td.p[2].y = cy + (int32_t)(l2 * sinf(r - 2.5f));
    lv_draw_triangle(lv_event_get_layer(e), &td);
}

static void rec_cb(lv_event_t *e)
{
    (void)e;
    if (!recording) {          /* new recording */
        n_pts = 1; px[0] = py[0] = 0;
        steps = 0; floors = 0;
        guiding = false;
    }
    recording = !recording;
    ui_hal_nav_record(recording || guiding);
    scr_nav_refresh();
}

static void back_cb(lv_event_t *e)
{
    (void)e;
    if (n_pts < 2) { ui_toast("Record a path first", C_AMBER, 1500); return; }
    guiding = !guiding;
    recording = false;
    ui_hal_nav_record(guiding);
    scr_nav_refresh();
}

static lv_obj_t *stat(lv_obj_t *p, int32_t x, int32_t y, const char *name)
{
    lv_obj_t *t = ui_tag(p, name, C_MUTED);
    lv_obj_set_pos(t, x, y);
    lv_obj_t *v = ui_label(p, F_TITLE, C_FG, "0");
    lv_obj_set_pos(v, x, y + 20);
    return v;
}

lv_obj_t *scr_nav_create(void)
{
    lv_obj_t *body;
    scr = ui_page("BREADCRUMB RETURN", C_GLOW, &body);
    lv_obj_add_event_cb(scr, deleted_cb, LV_EVENT_DELETE, NULL);

    map = lv_obj_create(body);
    lv_obj_remove_style_all(map);
    lv_obj_add_style(map, &st_card, 0);
    lv_obj_set_pos(map, 16, 16);
    lv_obj_set_size(map, 440, 360);
    lv_obj_remove_flag(map, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(map, map_draw_cb, LV_EVENT_DRAW_MAIN_END, NULL);
    lv_obj_t *n = ui_tag(map, "N " LV_SYMBOL_UP, C_MUTED);
    lv_obj_align(n, LV_ALIGN_TOP_RIGHT, 0, 0);

    lv_obj_t *p = ui_card(body, 472, 16, 312, 360);
    l_steps = stat(p, 0, 0, "STEPS");
    l_dist  = stat(p, 150, 0, "FROM START");
    l_floor = stat(p, 0, 64, "FLOORS");
    l_head  = stat(p, 150, 64, "HEADING");

    arrow = lv_obj_create(p);
    lv_obj_remove_style_all(arrow);
    lv_obj_set_size(arrow, 100, 100);
    lv_obj_set_pos(arrow, 0, 128);
    lv_obj_set_style_radius(arrow, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_border_width(arrow, 2, 0);
    lv_obj_set_style_border_color(arrow, C_LINE, 0);
    lv_obj_remove_flag(arrow, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(arrow, arrow_draw_cb, LV_EVENT_DRAW_MAIN_END, NULL);
    l_back = ui_label(p, F_BODY, C_MUTED, "");
    lv_obj_set_width(l_back, 280);
    lv_obj_set_pos(l_back, 116, 150);

    btn_rec = ui_button(p, "", C_GLOW, 136, 58);
    lv_obj_align(btn_rec, LV_ALIGN_BOTTOM_LEFT, 0, 0);
    lv_obj_add_event_cb(btn_rec, rec_cb, LV_EVENT_CLICKED, NULL);
    btn_back = ui_button(p, "", C_AMBER, 136, 58);
    lv_obj_align(btn_back, LV_ALIGN_BOTTOM_RIGHT, 0, 0);
    lv_obj_add_event_cb(btn_back, back_cb, LV_EVENT_CLICKED, NULL);

    scr_nav_refresh();
    return scr;
}

void scr_nav_refresh(void)
{
    if (!scr) return;
    float d = dist_home();
    lv_label_set_text_fmt(l_steps, "%u", (unsigned)steps);
    lv_label_set_text_fmt(l_dist, "%d m", (int)(d + 0.5f));  /* no %f: newlib-nano */
    lv_label_set_text_fmt(l_floor, "%+d", floors);
    static const char *const CARD[] = { "N", "NE", "E", "SE", "S", "SW", "W", "NW" };
    int idx = (int)((heading + 22.5f) / 45.0f) & 7;
    lv_label_set_text_fmt(l_head, "%s %d°", CARD[idx], (int)(heading + 0.5f) % 360);

    if (guiding) {
        if (d < 3) lv_label_set_text(l_back, "You're back at\nthe start!");
        else lv_label_set_text_fmt(l_back, "Follow the arrow\n%d m to go%s", (int)(d + 0.5f),
                                   floors ? (floors > 0 ? "\nGo DOWN" : "\nGo UP") : "");
        lv_obj_set_style_text_color(l_back, C_AMBER, 0);
        lv_obj_set_pos(l_back, 116, 150);
        lv_obj_remove_flag(arrow, LV_OBJ_FLAG_HIDDEN);
    } else {
        lv_label_set_text(l_back, recording ? "Recording your path...\nWalk normally." : "Start recording when\nyou head out.");
        lv_obj_set_style_text_color(l_back, C_MUTED, 0);
        lv_obj_set_pos(l_back, 0, 150);
        lv_obj_add_flag(arrow, LV_OBJ_FLAG_HIDDEN);
    }
    lv_label_set_text(lv_obj_get_child(btn_rec, 0), recording ? LV_SYMBOL_STOP "  STOP" : LV_SYMBOL_PLAY "  RECORD");
    lv_label_set_text(lv_obj_get_child(btn_back, 0), guiding ? "END" : "GUIDE BACK");
    lv_obj_invalidate(map);
    lv_obj_invalidate(arrow);
}

void scr_nav_add_step(float h, int8_t floor_delta)
{
    heading = h;
    if (recording && n_pts > 0 && n_pts < MAX_PTS) {
        float r = h / 57.2958f;
        px[n_pts] = px[n_pts - 1] + STEP_M * sinf(r);
        py[n_pts] = py[n_pts - 1] + STEP_M * cosf(r);
        n_pts++;
        steps++;
        floors = (int16_t)(floors + floor_delta);
    } else if (guiding && n_pts > 1) {
        /* walking back: retrace towards the start */
        float r = h / 57.2958f;
        float nx = px[n_pts - 1] + STEP_M * sinf(r), ny = py[n_pts - 1] + STEP_M * cosf(r);
        if (n_pts < MAX_PTS) { px[n_pts] = nx; py[n_pts] = ny; n_pts++; }
        else { px[n_pts - 1] = nx; py[n_pts - 1] = ny; }
        floors = (int16_t)(floors + floor_delta);
    }
    scr_nav_refresh();
}

bool scr_nav_guiding(void) { return guiding; }
