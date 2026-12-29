/* Paradox 2180 - camera: live view, take a picture, draw on it, send it to the phone */
#include <math.h>
#include "ui_internal.h"
void lv_image_cache_drop(const void *src);   /* LVGL public API, not in lvgl.h */

/* The view keeps the picture's shape. On the 480x320 panel it is exactly
 * 240x240 pixels, so the video is drawn without any scaling. */
#define VIEW_H      360
#define VIEW_W      ((VIEW_H * UI_CAM_W * UI_PX_H / UI_H * UI_W / UI_CAM_H + UI_PX_W / 2) / UI_PX_W)
#define PANEL_X     (16 + VIEW_W + 11)
#define PANEL_W     (UI_W - PANEL_X - 12)

#define SHAPES_MAX  12
#define SHAPE_MIN   6           /* camera pixels: shorter drags are ignored */
#define WARMUP      12U         /* frames before an automatic picture: lets the exposure settle */
#define NO_FRAME_MS 2500U

typedef enum { SH_SQUARE = 0, SH_CIRCLE, SH_ARROW, SH_KINDS } shape_kind_t;
typedef struct { uint8_t kind, color; int16_t x0, y0, x1, y1; } shape_t;   /* camera pixels */

/* The phone page uses the same list, in the same order. */
static const uint32_t INK[] = { 0xFF4D4D, 0xFFD23F, 0x5CF08A, 0xFFFFFF };
#define INK_N (sizeof INK / sizeof *INK)

static lv_obj_t *scr, *view, *img, *ink, *l_live, *l_wait, *p_live, *p_edit;
static lv_obj_t *b_tool[SH_KINDS], *b_color, *l_send, *l_light, *l_phone;
static lv_timer_t *tick;
static lv_image_dsc_t frame_dsc;
static shape_t  shapes[SHAPES_MAX], drag;
static uint8_t  n_shapes, tool, color;
static bool     frozen, dragging, sending, has_frame, auto_shot;
static uint32_t frames, t_frame, t_auto;

static void deleted_cb(lv_event_t *e)
{
    if (lv_event_get_target_obj(e) != scr) return;
    if (tick) lv_timer_delete(tick);
    tick = NULL;
    scr = view = img = ink = l_live = l_wait = p_live = p_edit = b_color = l_send = l_light = l_phone = NULL;
    memset(b_tool, 0, sizeof b_tool);
    frozen = dragging = has_frame = auto_shot = false;
}

static void show(lv_obj_t *o, bool on)
{
    if (on) lv_obj_remove_flag(o, LV_OBJ_FLAG_HIDDEN);
    else    lv_obj_add_flag(o, LV_OBJ_FLAG_HIDDEN);
}

/* ---------- drawing ---------- */

static void line(lv_layer_t *l, lv_draw_line_dsc_t *d, float x0, float y0, float x1, float y1)
{
    d->p1.x = (lv_value_precise_t)x0; d->p1.y = (lv_value_precise_t)y0;
    d->p2.x = (lv_value_precise_t)x1; d->p2.y = (lv_value_precise_t)y1;
    lv_draw_line(l, d);
}

static void draw_shape(lv_layer_t *l, const lv_area_t *a, const shape_t *s)
{
    const float k = (float)lv_area_get_width(a) / UI_CAM_W;
    const float x0 = (float)a->x1 + s->x0 * k, y0 = (float)a->y1 + s->y0 * k;
    const float x1 = (float)a->x1 + s->x1 * k, y1 = (float)a->y1 + s->y1 * k;
    const float len = sqrtf((x1 - x0) * (x1 - x0) + (y1 - y0) * (y1 - y0));

    for (int pass = 0; pass < 2; pass++) {               /* dark edge first: visible on any picture */
        const int32_t w = UI_S(pass ? 5 : 9);
        const lv_color_t c = pass ? lv_color_hex(INK[s->color]) : lv_color_hex(0x000000);
        const lv_opa_t o = pass ? LV_OPA_COVER : LV_OPA_50;
        if (s->kind == SH_CIRCLE) {                      /* pressed point = center */
            lv_draw_arc_dsc_t d;
            lv_draw_arc_dsc_init(&d);
            d.color = c; d.opa = o; d.width = w;
            d.center.x = (int32_t)x0; d.center.y = (int32_t)y0;
            d.radius = (uint16_t)(len + (float)w * 0.5f);
            d.start_angle = 0; d.end_angle = 360;
            lv_draw_arc(l, &d);
            continue;
        }
        lv_draw_line_dsc_t d;
        lv_draw_line_dsc_init(&d);
        d.color = c; d.opa = o; d.width = w;
        d.round_start = d.round_end = 1;
        if (s->kind == SH_SQUARE) {
            line(l, &d, x0, y0, x1, y0); line(l, &d, x1, y0, x1, y1);
            line(l, &d, x1, y1, x0, y1); line(l, &d, x0, y1, x0, y0);
        } else if (len > 1.0f) {                         /* arrow: the tip is where the finger lifts */
            const float h = LV_MIN((float)UI_S(26), len * 0.5f);
            const float ux = (x1 - x0) / len * h, uy = (y1 - y0) / len * h;
            line(l, &d, x0, y0, x1, y1);
            line(l, &d, x1, y1, x1 - ux * 0.82f + uy * 0.57f, y1 - uy * 0.82f - ux * 0.57f);
            line(l, &d, x1, y1, x1 - ux * 0.82f - uy * 0.57f, y1 - uy * 0.82f + ux * 0.57f);
        }
    }
}

static void ink_draw_cb(lv_event_t *e)
{
    lv_layer_t *l = lv_event_get_layer(e);
    lv_area_t a;
    lv_obj_get_coords(ink, &a);
    for (uint8_t i = 0; i < n_shapes; i++) draw_shape(l, &a, &shapes[i]);
    if (dragging) draw_shape(l, &a, &drag);
}

static void ink_touch_cb(lv_event_t *e)
{
    const lv_event_code_t c = lv_event_get_code(e);
    if (!frozen) return;
    if (c == LV_EVENT_PRESSED || c == LV_EVENT_PRESSING) {
        lv_area_t a;
        lv_point_t p;
        lv_obj_get_coords(ink, &a);
        lv_indev_get_point(lv_indev_active(), &p);
        const int16_t x = (int16_t)LV_CLAMP(0, (p.x - a.x1) * UI_CAM_W / lv_area_get_width(&a), UI_CAM_W - 1);
        const int16_t y = (int16_t)LV_CLAMP(0, (p.y - a.y1) * UI_CAM_H / lv_area_get_height(&a), UI_CAM_H - 1);
        if (c == LV_EVENT_PRESSED) {
            if (n_shapes >= SHAPES_MAX) { ui_toast("That's the maximum. Tap UNDO first", C_AMBER, 1800); return; }
            drag = (shape_t){ tool, color, x, y, x, y };
            dragging = true;
        } else if (!dragging || (drag.x1 == x && drag.y1 == y)) return;
        drag.x1 = x;
        drag.y1 = y;
    } else {                                             /* RELEASED or PRESS_LOST */
        if (!dragging) return;
        dragging = false;
        const int32_t dx = LV_ABS(drag.x1 - drag.x0), dy = LV_ABS(drag.y1 - drag.y0);
        if (drag.kind == SH_SQUARE ? (dx >= SHAPE_MIN && dy >= SHAPE_MIN) : (dx + dy >= SHAPE_MIN))
            shapes[n_shapes++] = drag;
    }
    lv_obj_invalidate(ink);
}

/* ---------- live view <-> picture ---------- */

static void refresh(void)
{
    if (!scr) return;
    show(p_live, !frozen);
    show(p_edit, frozen);
    show(l_live, !frozen && has_frame);
    show(l_wait, !has_frame);
    lv_label_set_text(l_light, ui_st.flash_on ? "LIGHT ON" : "LIGHT");
    lv_label_set_text(l_phone, ui_st.bt ? LV_SYMBOL_BLUETOOTH " Phone ready" : LV_SYMBOL_BLUETOOTH " No phone");
    lv_obj_set_style_text_color(l_phone, ui_st.bt ? C_GLOW : C_MUTED, 0);
    for (int i = 0; i < SH_KINDS; i++) {
        lv_obj_set_style_border_color(b_tool[i], i == tool ? C_CYAN : C_LINE, 0);
        lv_obj_set_style_text_color(lv_obj_get_child(b_tool[i], 0), i == tool ? C_CYAN : C_FG, 0);
    }
    lv_obj_set_style_border_color(b_color, lv_color_hex(INK[color]), 0);
    lv_obj_set_style_text_color(lv_obj_get_child(b_color, 0), lv_color_hex(INK[color]), 0);
}

static void freeze(void)
{
    frozen = true;
    auto_shot = false;
    n_shapes = 0;
    if (!sending) lv_label_set_text(l_send, LV_SYMBOL_UPLOAD "  SEND");
    ui_hal_scan(false);
    ui_photo_flash();
    refresh();
}

static void go_live(void)
{
    frozen = dragging = false;
    n_shapes = 0;
    frames = 0;
    t_frame = lv_tick_get();
    ui_hal_scan(true);
    lv_obj_invalidate(ink);
    refresh();
}

/* Red button, voice command and the PHOTO button all end here. */
void ui_photo_take(void)
{
    if (ui_st.cur != SCR_SCAN) {
        ui_go(SCR_SCAN);
        auto_shot = true;                                /* the picture is taken when the video runs */
        t_auto = lv_tick_get();
        return;
    }
    if (frozen) { ui_toast("Tap NEW for another picture", C_CYAN, 1800); return; }
    if (!has_frame) { ui_toast("No picture from the camera", C_AMBER, 2000); ui_sound(UI_SND_ERROR); return; }
    freeze();
}

bool scr_scan_live(void) { return scr && !frozen; }

static void tick_cb(lv_timer_t *t)
{
    (void)t;
    if (!frozen && has_frame && lv_tick_elaps(t_frame) > NO_FRAME_MS) {      /* camera unplugged */
        has_frame = false;
        show(img, false);
    }
    if (auto_shot && lv_tick_elaps(t_auto) > 6000U) {
        auto_shot = false;
        ui_toast("No picture from the camera", C_AMBER, 2000);
        ui_sound(UI_SND_ERROR);
    }
    refresh();
}

void scr_scan_frame(const uint8_t *rgb565, uint16_t w, uint16_t h)
{
    if (!scr || !rgb565 || frozen) return;
    memset(&frame_dsc, 0, sizeof frame_dsc);
    frame_dsc.header.magic = LV_IMAGE_HEADER_MAGIC;
    frame_dsc.header.cf = LV_COLOR_FORMAT_RGB565;
    frame_dsc.header.w = w;
    frame_dsc.header.h = h;
    frame_dsc.header.stride = (uint32_t)w * 2;
    frame_dsc.data = rgb565;
    frame_dsc.data_size = (uint32_t)w * h * 2;
    lv_image_cache_drop(&frame_dsc);
    lv_image_set_src(img, &frame_dsc);
    lv_image_set_scale_x(img, (uint32_t)(256 * UI_SX(VIEW_W) / w));
    lv_image_set_scale_y(img, (uint32_t)(256 * UI_SY(VIEW_H) / h));
    t_frame = lv_tick_get();
    frames++;
    if (!has_frame) { has_frame = true; show(img, true); refresh(); }
    if (auto_shot && frames >= WARMUP) freeze();
}

/* ---------- send ---------- */

static void send_cb(lv_event_t *e)
{
    (void)e;
    static char s[SHAPES_MAX * 28 + 4];                  /* [[kind,color,x0,y0,x1,y1],...] */
    char when[8];
    if (sending) return;
    size_t n = 0;
    s[n++] = '[';
    for (uint8_t i = 0; i < n_shapes; i++)
        n += (size_t)snprintf(s + n, sizeof s - n, "%s[%u,%u,%d,%d,%d,%d]", i ? "," : "", shapes[i].kind, shapes[i].color,
                              shapes[i].x0, shapes[i].y0, shapes[i].x1, shapes[i].y1);
    s[n++] = ']';
    s[n] = '\0';
    snprintf(when, sizeof when, "%02u:%02u", ui_st.hour % 24U, ui_st.minute % 60U);
    const int r = ui_hal_photo_send(s, when);
    if (r == 0) { sending = true; lv_label_set_text(l_send, "SENDING"); return; }
    ui_toast(r == -1 ? "Connect your phone first" : "Could not send the picture", C_AMBER, 2200);
    ui_sound(UI_SND_ERROR);
}

void ui_photo_progress(int pct)
{
    if (pct >= 0 && pct < 100) {
        if (scr) lv_label_set_text_fmt(l_send, "SENDING %d%%", pct);
        return;
    }
    sending = false;
    if (scr) lv_label_set_text(l_send, pct < 0 ? LV_SYMBOL_UPLOAD "  SEND" : LV_SYMBOL_OK "  SENT");
    ui_toast(pct < 0 ? "The picture did not arrive. Try again" : LV_SYMBOL_OK "  Picture is on your phone",
             pct < 0 ? C_AMBER : C_GLOW, 2200);
    ui_sound(pct < 0 ? UI_SND_ERROR : UI_SND_OK);
}

/* ---------- screen ---------- */

static void photo_cb(lv_event_t *e) { (void)e; ui_photo_take(); }
static void light_cb(lv_event_t *e) { (void)e; ui_flash_toggle(); refresh(); }
static void new_cb(lv_event_t *e)   { (void)e; go_live(); }
static void tool_cb(lv_event_t *e)  { tool = (uint8_t)(uintptr_t)lv_event_get_user_data(e); refresh(); }
static void color_cb(lv_event_t *e) { (void)e; color = (uint8_t)((color + 1U) % INK_N); refresh(); }
static void undo_cb(lv_event_t *e)  { (void)e; if (n_shapes) { n_shapes--; lv_obj_invalidate(ink); } }

static lv_obj_t *button(lv_obj_t *p, const char *t, lv_color_t c, int col, int row, int cols, lv_event_cb_t cb, uintptr_t arg)
{
    const int32_t gap = 10, w = (PANEL_W - gap) / 2, h = (VIEW_H - 3 * gap) / 4;
    lv_obj_t *b = ui_button(p, t, c, cols == 2 ? PANEL_W : w, h);
    lv_obj_set_pos(b, col * (w + gap), row * (h + gap));
    lv_obj_add_event_cb(b, cb, LV_EVENT_CLICKED, (void *)arg);
    return b;
}

static lv_obj_t *panel(lv_obj_t *body)
{
    lv_obj_t *p = lv_obj_create(body);
    lv_obj_remove_style_all(p);
    lv_obj_set_pos(p, PANEL_X, 16);
    lv_obj_set_size(p, PANEL_W, VIEW_H);
    lv_obj_remove_flag(p, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_CLICKABLE);
    return p;
}

lv_obj_t *scr_scan_create(void)
{
    lv_obj_t *body;
    scr = ui_page("CAMERA", C_CYAN, &body);
    lv_obj_add_event_cb(scr, deleted_cb, LV_EVENT_DELETE, NULL);
    n_shapes = 0;
    frames = 0;
    t_frame = lv_tick_get();

    view = lv_obj_create(body);
    lv_obj_remove_style_all(view);
    lv_obj_set_pos(view, 16, 16);
    lv_obj_set_size(view, VIEW_W, VIEW_H);
    /* No rounded clipping: it makes LVGL render the view through an extra
     * layer each frame, which made nearby labels flicker on the board. */
    lv_obj_set_style_bg_opa(view, LV_OPA_COVER, 0);
    lv_obj_set_style_bg_color(view, lv_color_hex(0x0B1830), 0);
    lv_obj_remove_flag(view, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_CLICKABLE);

    img = lv_image_create(view);
    lv_obj_add_flag(img, LV_OBJ_FLAG_HIDDEN);
    lv_obj_center(img);
    l_wait = ui_label(view, F_BODY, C_MUTED, "Waiting for the camera...");
    lv_obj_center(l_wait);
    l_live = ui_tag(view, LV_SYMBOL_BULLET " LIVE", C_RED);
    lv_obj_align(l_live, LV_ALIGN_TOP_RIGHT, -12, 12);
    lv_obj_set_style_bg_color(l_live, lv_color_hex(0x000000), 0);     /* readable on a bright picture */
    lv_obj_set_style_bg_opa(l_live, LV_OPA_70, 0);
    lv_obj_set_style_pad_all(l_live, 5, 0);
    lv_obj_set_style_radius(l_live, 6, 0);

    ink = lv_obj_create(view);
    lv_obj_remove_style_all(ink);
    lv_obj_set_size(ink, VIEW_W, VIEW_H);
    lv_obj_remove_flag(ink, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_GESTURE_BUBBLE);
    lv_obj_add_event_cb(ink, ink_draw_cb, LV_EVENT_DRAW_MAIN_END, NULL);
    lv_obj_add_event_cb(ink, ink_touch_cb, LV_EVENT_PRESSED, NULL);
    lv_obj_add_event_cb(ink, ink_touch_cb, LV_EVENT_PRESSING, NULL);
    lv_obj_add_event_cb(ink, ink_touch_cb, LV_EVENT_RELEASED, NULL);
    lv_obj_add_event_cb(ink, ink_touch_cb, LV_EVENT_PRESS_LOST, NULL);

    p_live = panel(body);
    l_phone = ui_label(p_live, F_BODY, C_MUTED, "");
    lv_obj_align(l_phone, LV_ALIGN_TOP_MID, 0, 30);
    button(p_live, LV_SYMBOL_IMAGE "  PHOTO", C_BTN_R, 0, 2, 2, photo_cb, 0);
    l_light = lv_obj_get_child(button(p_live, "LIGHT", C_BTN_G, 0, 3, 2, light_cb, 0), 0);

    p_edit = panel(body);
    b_tool[SH_SQUARE] = button(p_edit, "SQUARE", C_LINE, 0, 0, 1, tool_cb, SH_SQUARE);
    b_tool[SH_CIRCLE] = button(p_edit, "CIRCLE", C_LINE, 1, 0, 1, tool_cb, SH_CIRCLE);
    b_tool[SH_ARROW]  = button(p_edit, "ARROW",  C_LINE, 0, 1, 1, tool_cb, SH_ARROW);
    b_color           = button(p_edit, "COLOR",  C_LINE, 1, 1, 1, color_cb, 0);
    button(p_edit, "UNDO", C_AMBER, 0, 2, 1, undo_cb, 0);
    button(p_edit, "NEW",  C_BTN_R, 1, 2, 1, new_cb, 0);
    l_send = lv_obj_get_child(button(p_edit, LV_SYMBOL_UPLOAD "  SEND", C_GLOW, 0, 3, 2, send_cb, 0), 0);
    if (sending) lv_label_set_text(l_send, "SENDING");

    tick = lv_timer_create(tick_cb, 300, NULL);
    refresh();
    return scr;
}
