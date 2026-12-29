/* Paradox 2180 - breadcrumb navigation: record your path, then find the way back (no GPS) */
#include "ui_internal.h"
#include <math.h>

#define MAX_PTS     600
#define STEP_M      0.7f        /* step length: set it to yours */
#define REACH_M     2.0f        /* close enough to a crumb to go on to the next */
#define HOME_M      3.0f

/* The path: crumbs in metres from the start, +y = north. When it is full,
 * every second crumb is dropped and the spacing doubles. */
static float px[MAX_PTS], py[MAX_PTS];
static uint16_t n_pts, spacing, since;
static uint16_t crumb;                  /* guiding: the crumb to walk to next */
static float cx, cy;                    /* where you are now */
static uint32_t steps;
static int16_t floors;
static float heading;
static bool recording, guiding, arrived;

static ui_compass_t cmp_state;
static uint8_t cmp_pct;
static bool ask_north;                  /* calibrated, mounting angle not set yet */

static lv_obj_t *scr, *map, *l_steps, *l_dist, *l_floor, *l_head, *btn_rec, *btn_back, *btn_cmp, *arrow, *l_back;

static void deleted_cb(lv_event_t *e)
{
    if (lv_event_get_target_obj(e) == scr)
        scr = map = l_steps = l_dist = l_floor = l_head = btn_rec = btn_back = btn_cmp = arrow = l_back = NULL;
}

static float gap(float ax, float ay, float bx, float by) { return sqrtf((ax - bx) * (ax - bx) + (ay - by) * (ay - by)); }
static float dist_home(void) { return sqrtf(cx * cx + cy * cy); }

/* walking distance back along the crumbs */
static float path_left(void)
{
    if (!n_pts) return 0;
    float d = gap(cx, cy, px[crumb], py[crumb]);
    for (uint16_t i = crumb; i > 0; i--) d += gap(px[i], py[i], px[i - 1], py[i - 1]);
    return d;
}

static void drop_crumb(void)
{
    if (++since < spacing) return;
    since = 0;
    if (n_pts == MAX_PTS) {
        for (uint16_t i = 0; i < MAX_PTS / 2; i++) { px[i] = px[2 * i]; py[i] = py[2 * i]; }
        n_pts = MAX_PTS / 2;
        spacing *= 2;
    }
    px[n_pts] = cx; py[n_pts] = cy;
    n_pts++;
}

/* Move on to the earliest crumb within reach: follows the path, but skips loops. */
static void next_crumb(void)
{
    for (uint16_t j = 0; j <= crumb; j++)
        if (gap(cx, cy, px[j], py[j]) < REACH_M) { crumb = j ? (uint16_t)(j - 1) : 0; break; }
    if (crumb == 0 && dist_home() < HOME_M && !arrived) {
        arrived = true;
        ui_sound(UI_SND_OK);
        ui_toast(LV_SYMBOL_OK "  You're back at the start", C_GLOW, 3000);
    }
}

/* direction to the next crumb, relative to where you face */
static float back_angle(void)
{
    if (!n_pts) return 0;
    float rel = atan2f(px[crumb] - cx, py[crumb] - cy) * 57.2958f - heading;   /* 0 = north, clockwise */
    while (rel < 0) rel += 360;
    while (rel >= 360) rel -= 360;
    return rel;
}

static void tell_position(void)
{
    ui_hal_nav_position(cx, cy, heading, steps, floors, recording ? UI_NAV_REC : guiding ? UI_NAV_BACK : UI_NAV_IDLE);
}

static void map_draw_cb(lv_event_t *e)
{
    lv_obj_t *o = lv_event_get_target_obj(e);
    lv_layer_t *layer = lv_event_get_layer(e);
    lv_area_t a;
    lv_obj_get_coords(o, &a);
    int32_t ox = (a.x1 + a.x2) / 2, oy = (a.y1 + a.y2) / 2;

    /* scale to fit the whole path */
    float ext = 10;
    for (uint16_t i = 0; i < n_pts; i++) {
        if (fabsf(px[i]) > ext) ext = fabsf(px[i]);
        if (fabsf(py[i]) > ext) ext = fabsf(py[i]);
    }
    if (fabsf(cx) > ext) ext = fabsf(cx);
    if (fabsf(cy) > ext) ext = fabsf(cy);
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
    for (uint16_t i = 1; i <= n_pts; i++) {
        /* the last piece joins the newest crumb to where you are */
        if (i == n_pts && guiding) break;
        float ex = i < n_pts ? px[i] : cx, ey = i < n_pts ? py[i] : cy;
        d.color = !guiding ? C_GLOW : i <= crumb + 1 ? C_AMBER : C_LINE;      /* grey: already walked back */
        d.p1.x = ox + (int32_t)(px[i - 1] * s); d.p1.y = oy - (int32_t)(py[i - 1] * s);
        d.p2.x = ox + (int32_t)(ex * s);        d.p2.y = oy - (int32_t)(ey * s);
        lv_draw_line(layer, &d);
    }

    /* start marker */
    lv_draw_arc_dsc_t ad;
    lv_draw_arc_dsc_init(&ad);
    ad.color = C_GLOW;
    ad.width = UI_S(3);
    ad.center.x = ox; ad.center.y = oy;
    ad.radius = (uint16_t)UI_S(12);
    ad.start_angle = 0; ad.end_angle = 360;
    lv_draw_arc(layer, &ad);

    /* current position, pointing where you face */
    if (n_pts) {
        int32_t x = ox + (int32_t)(cx * s), y = oy - (int32_t)(cy * s);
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
    int32_t ox = (a.x1 + a.x2) / 2, oy = (a.y1 + a.y2) / 2;
    float r = (back_angle() - 90) / 57.2958f;
    lv_draw_triangle_dsc_t td;
    lv_draw_triangle_dsc_init(&td);
    td.color = C_AMBER;
    const float l1 = (float)UI_S(44), l2 = (float)UI_S(30);
    td.p[0].x = ox + (int32_t)(l1 * cosf(r));        td.p[0].y = oy + (int32_t)(l1 * sinf(r));
    td.p[1].x = ox + (int32_t)(l2 * cosf(r + 2.5f)); td.p[1].y = oy + (int32_t)(l2 * sinf(r + 2.5f));
    td.p[2].x = ox + (int32_t)(l2 * cosf(r - 2.5f)); td.p[2].y = oy + (int32_t)(l2 * sinf(r - 2.5f));
    lv_draw_triangle(lv_event_get_layer(e), &td);
}

static void rec_cb(lv_event_t *e)
{
    (void)e;
    if (!recording) {          /* new recording */
        n_pts = 1; px[0] = py[0] = 0;
        cx = cy = 0;
        spacing = 1; since = 0;
        steps = 0; floors = 0;
        guiding = false;
        ui_hal_nav_record(true);
    }
    recording = !recording;
    tell_position();
    scr_nav_refresh();
}

static void back_cb(lv_event_t *e)
{
    (void)e;
    if (!guiding && dist_home() < HOME_M && n_pts < 5) { ui_toast("Record a path first", C_AMBER, 1500); return; }
    guiding = !guiding;
    recording = false;
    arrived = false;
    crumb = n_pts ? (uint16_t)(n_pts - 1) : 0;
    if (guiding) next_crumb();
    tell_position();
    scr_nav_refresh();
}

static void cmp_cb(lv_event_t *e)
{
    (void)e;
    if (cmp_state == UI_CMP_NONE) { ui_toast("Compass not found", C_AMBER, 1800); return; }
    if (cmp_state == UI_CMP_RUNNING) return;
    if (ask_north) {
        ask_north = false;
        ui_hal_nav_set_north();
        ui_toast(LV_SYMBOL_OK "  North saved", C_GLOW, 1800);
    } else ui_hal_nav_calibrate();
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

    btn_cmp = ui_button(scr, "", C_CYAN, 168, 40);
    lv_obj_align(btn_cmp, LV_ALIGN_TOP_RIGHT, -12, UI_BAR_H + 6);
    lv_obj_add_event_cb(btn_cmp, cmp_cb, LV_EVENT_CLICKED, NULL);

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

    if (cmp_state == UI_CMP_RUNNING) {
        lv_label_set_text_fmt(l_back, "Calibrating  %u %%\nTurn Paradox slowly in\nevery direction.", cmp_pct);
    } else if (ask_north) {
        lv_label_set_text(l_back, "Point the top edge north,\nthen tap SET NORTH.");
    } else if (guiding) {
        if (arrived) lv_label_set_text(l_back, "You're back at\nthe start!");
        else lv_label_set_text_fmt(l_back, "Follow the arrow\n%d m to go%s", (int)(path_left() + 0.5f),
                                   floors ? (floors > 0 ? "\nGo DOWN" : "\nGo UP") : "");
    } else if (recording) {
        lv_label_set_text(l_back, "Recording your path...\nHold it flat and walk.");
    } else if (cmp_state == UI_CMP_FAIL) {
        lv_label_set_text(l_back, "Calibration failed. Move away\nfrom metal and turn it more.");
    } else {
        lv_label_set_text(l_back, cmp_state == UI_CMP_OK ? "Start recording when\nyou head out."
                                                         : "Compass not calibrated:\nnorth is only a guess.");
    }
    bool show_arrow = guiding && cmp_state != UI_CMP_RUNNING && !ask_north;
    bool hint = cmp_state == UI_CMP_RUNNING || ask_north;
    lv_obj_set_style_text_color(l_back, hint ? C_CYAN : guiding ? C_AMBER : C_MUTED, 0);
    lv_obj_set_pos(l_back, show_arrow ? 116 : 0, 150);
    if (show_arrow) lv_obj_remove_flag(arrow, LV_OBJ_FLAG_HIDDEN);
    else            lv_obj_add_flag(arrow, LV_OBJ_FLAG_HIDDEN);
    lv_label_set_text(lv_obj_get_child(btn_cmp, 0), ask_north ? "SET NORTH" : "CALIBRATE");
    lv_label_set_text(lv_obj_get_child(btn_rec, 0), recording ? LV_SYMBOL_STOP "  STOP" : LV_SYMBOL_PLAY "  RECORD");
    lv_label_set_text(lv_obj_get_child(btn_back, 0), guiding ? "END" : "GO BACK");
    lv_obj_invalidate(map);
    lv_obj_invalidate(arrow);
}

void scr_nav_add_step(float h, int8_t floor_delta)
{
    heading = h;
    if (recording || guiding) {
        float r = h / 57.2958f;
        cx += STEP_M * sinf(r);
        cy += STEP_M * cosf(r);
        steps++;
        floors = (int16_t)(floors + floor_delta);
        if (recording) drop_crumb();
        else next_crumb();
        tell_position();
    }
    scr_nav_refresh();
}

void scr_nav_add_floor(int8_t delta)
{
    if (!recording && !guiding) return;
    floors = (int16_t)(floors + delta);
    tell_position();
    scr_nav_refresh();
}

void scr_nav_compass(ui_compass_t s, uint8_t percent, float h)
{
    if (cmp_state == UI_CMP_RUNNING && s != UI_CMP_RUNNING) {
        if (s == UI_CMP_OK) { ask_north = true; ui_sound(UI_SND_OK); }
        else ui_sound(UI_SND_ERROR);
    }
    if (s == UI_CMP_RUNNING) ask_north = false;
    float d = fabsf(h - heading);
    if (d > 180) d = 360 - d;
    bool redraw = s != cmp_state || percent / 5 != cmp_pct / 5 || d >= 2.0f;  /* don't repaint the map for nothing */
    cmp_state = s;
    cmp_pct = percent;
    if (!redraw) return;
    heading = h;
    scr_nav_refresh();
}
