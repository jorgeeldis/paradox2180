/* Paradox 2180 - small reusable widgets and vector icons */
#include "ui_internal.h"

/* ================= vector icons =================
 * Each icon is drawn on a 48x48 grid and scaled to the object size,
 * so no image files or icon fonts are needed. */

typedef struct {
    lv_layer_t *layer;
    int32_t x0, y0, s100;   /* origin and scale (x100) */
    lv_color_t c;
} pen_t;

#define PX(p, v) ((p)->x0 + (int32_t)((v) * (p)->s100 / 100))
#define PY(p, v) ((p)->y0 + (int32_t)((v) * (p)->s100 / 100))
#define PS(p, v) ((int32_t)((v) * (p)->s100 / 100) < 1 ? 1 : (int32_t)((v) * (p)->s100 / 100))

static void pen_line(pen_t *p, int x1, int y1, int x2, int y2, int w)
{
    lv_draw_line_dsc_t d;
    lv_draw_line_dsc_init(&d);
    d.color = p->c;
    d.width = PS(p, w);
    d.round_start = 1;
    d.round_end = 1;
    d.p1.x = PX(p, x1); d.p1.y = PY(p, y1);
    d.p2.x = PX(p, x2); d.p2.y = PY(p, y2);
    lv_draw_line(p->layer, &d);
}

static void pen_arc(pen_t *p, int cx, int cy, int r, int a0, int a1, int w)
{
    lv_draw_arc_dsc_t d;
    lv_draw_arc_dsc_init(&d);
    d.color = p->c;
    d.width = PS(p, w);
    d.center.x = PX(p, cx); d.center.y = PY(p, cy);
    d.radius = (uint16_t)PS(p, r);
    d.start_angle = a0; d.end_angle = a1;
    d.rounded = 1;
    lv_draw_arc(p->layer, &d);
}

static void pen_rect(pen_t *p, int x1, int y1, int x2, int y2, int r, int w, bool filled, lv_opa_t opa)
{
    lv_draw_rect_dsc_t d;
    lv_draw_rect_dsc_init(&d);
    d.radius = r < 0 ? LV_RADIUS_CIRCLE : PS(p, r);
    if (filled) { d.bg_color = p->c; d.bg_opa = opa; d.border_width = 0; }
    else { d.bg_opa = LV_OPA_TRANSP; d.border_color = p->c; d.border_width = PS(p, w); d.border_opa = opa; }
    lv_area_t a = { PX(p, x1), PY(p, y1), PX(p, x2), PY(p, y2) };
    lv_draw_rect(p->layer, &d, &a);
}

static void pen_dot(pen_t *p, int cx, int cy, int r)
{
    pen_rect(p, cx - r, cy - r, cx + r, cy + r, -1, 0, true, LV_OPA_COVER);
}

static void pen_tri(pen_t *p, int x1, int y1, int x2, int y2, int x3, int y3, lv_opa_t opa)
{
    lv_draw_triangle_dsc_t d;
    lv_draw_triangle_dsc_init(&d);
    d.color = p->c;
    d.opa = opa;
    d.p[0].x = PX(p, x1); d.p[0].y = PY(p, y1);
    d.p[1].x = PX(p, x2); d.p[1].y = PY(p, y2);
    d.p[2].x = PX(p, x3); d.p[2].y = PY(p, y3);
    lv_draw_triangle(p->layer, &d);
}

static void icon_draw_cb(lv_event_t *e)
{
    lv_obj_t *o = lv_event_get_target_obj(e);
    lv_area_t a;
    lv_obj_get_coords(o, &a);
    pen_t p = {
        .layer = lv_event_get_layer(e),
        .x0 = a.x1, .y0 = a.y1,
        .s100 = lv_area_get_width(&a) * 100 / 48,
        .c = lv_obj_get_style_line_color(o, LV_PART_MAIN),
    };
    switch ((ui_icon_t)(intptr_t)lv_obj_get_user_data(o)) {
    case ICON_SCAN:     /* camera */
        pen_rect(&p, 6, 14, 42, 38, 5, 3, false, LV_OPA_COVER);
        pen_rect(&p, 17, 9, 29, 14, 2, 3, false, LV_OPA_COVER);
        pen_arc(&p, 24, 26, 7, 0, 360, 3);
        pen_dot(&p, 36, 19, 2);
        break;
    case ICON_LIGHT:    /* flashlight with beam */
        pen_rect(&p, 6, 20, 24, 28, 2, 3, false, LV_OPA_COVER);
        pen_line(&p, 24, 20, 31, 14, 3); pen_line(&p, 24, 28, 31, 34, 3);
        pen_line(&p, 31, 14, 31, 34, 3);
        pen_line(&p, 36, 16, 43, 11, 3); pen_line(&p, 37, 24, 45, 24, 3); pen_line(&p, 36, 32, 43, 37, 3);
        break;
    case ICON_GUARD:    /* padlock */
        pen_rect(&p, 11, 22, 37, 42, 4, 3, false, LV_OPA_COVER);
        pen_arc(&p, 24, 20, 9, 180, 360, 3);
        pen_line(&p, 15, 20, 15, 22, 3); pen_line(&p, 33, 20, 33, 22, 3);
        pen_dot(&p, 24, 30, 3); pen_line(&p, 24, 30, 24, 36, 3);
        break;
    case ICON_JOURNAL:  /* notebook */
        pen_rect(&p, 11, 5, 37, 43, 3, 3, false, LV_OPA_COVER);
        pen_line(&p, 17, 15, 31, 15, 3); pen_line(&p, 17, 23, 31, 23, 3); pen_line(&p, 17, 31, 26, 31, 3);
        break;
    case ICON_CLIMATE:  /* thermometer */
        pen_rect(&p, 19, 4, 29, 32, -1, 3, false, LV_OPA_COVER);
        pen_dot(&p, 24, 36, 8);
        pen_line(&p, 24, 12, 24, 34, 4);
        pen_line(&p, 33, 10, 38, 10, 2); pen_line(&p, 33, 17, 38, 17, 2); pen_line(&p, 33, 24, 38, 24, 2);
        break;
    case ICON_MUSIC:    /* two notes */
        pen_line(&p, 18, 13, 18, 34, 3); pen_line(&p, 36, 9, 36, 30, 3);
        pen_line(&p, 18, 13, 36, 9, 5);
        pen_dot(&p, 14, 35, 5); pen_dot(&p, 32, 31, 5);
        break;
    case ICON_NAV:      /* compass */
        pen_arc(&p, 24, 24, 19, 0, 360, 3);
        pen_tri(&p, 24, 9, 30, 24, 18, 24, LV_OPA_COVER);
        pen_tri(&p, 24, 39, 30, 24, 18, 24, LV_OPA_40);
        break;
    case ICON_CHESS:    /* pawn */
        pen_dot(&p, 24, 12, 6);
        pen_tri(&p, 15, 37, 33, 37, 24, 16, LV_OPA_COVER);
        pen_rect(&p, 11, 37, 37, 43, 2, 0, true, LV_OPA_COVER);
        break;
    case ICON_SETTINGS: /* gear */
        for (int i = 0; i < 8; i++) {
            int32_t s = lv_trigo_sin(i * 45), c = lv_trigo_cos(i * 45);
            pen_line(&p, 24 + (c * 11 >> 15), 24 + (s * 11 >> 15), 24 + (c * 18 >> 15), 24 + (s * 18 >> 15), 6);
        }
        pen_arc(&p, 24, 24, 12, 0, 360, 4);
        pen_dot(&p, 24, 24, 3);
        break;
    case ICON_MIC:
        pen_rect(&p, 18, 5, 30, 30, -1, 3, false, LV_OPA_COVER);
        pen_arc(&p, 24, 23, 12, 0, 180, 3);
        pen_line(&p, 24, 35, 24, 42, 3); pen_line(&p, 17, 42, 31, 42, 3);
        break;
    case ICON_WARN:
        pen_line(&p, 24, 6, 44, 41, 3); pen_line(&p, 44, 41, 4, 41, 3); pen_line(&p, 4, 41, 24, 6, 3);
        pen_line(&p, 24, 17, 24, 29, 4); pen_dot(&p, 24, 35, 2);
        break;
    }
}

lv_obj_t *ui_icon(lv_obj_t *parent, ui_icon_t id, int32_t size, lv_color_t color)
{
    lv_obj_t *o = lv_obj_create(parent);
    lv_obj_remove_style_all(o);
    lv_obj_set_size(o, size, size);
    lv_obj_remove_flag(o, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_user_data(o, (void *)(intptr_t)id);
    lv_obj_set_style_line_color(o, color, 0);
    lv_obj_add_event_cb(o, icon_draw_cb, LV_EVENT_DRAW_MAIN, NULL);
    return o;
}

void ui_icon_set_color(lv_obj_t *icon, lv_color_t color)
{
    lv_obj_set_style_line_color(icon, color, 0);
    lv_obj_invalidate(icon);
}

/* ================= basic widgets ================= */

lv_obj_t *ui_card(lv_obj_t *parent, int32_t x, int32_t y, int32_t w, int32_t h)
{
    lv_obj_t *c = lv_obj_create(parent);
    lv_obj_remove_style_all(c);
    lv_obj_add_style(c, &st_card, 0);
    lv_obj_set_pos(c, x, y);
    lv_obj_set_size(c, w, h);
    lv_obj_remove_flag(c, LV_OBJ_FLAG_SCROLLABLE);
    return c;
}

lv_obj_t *ui_label(lv_obj_t *parent, const lv_font_t *font, lv_color_t color, const char *text)
{
    lv_obj_t *l = lv_label_create(parent);
    lv_obj_set_style_text_font(l, font, 0);
    lv_obj_set_style_text_color(l, color, 0);
    lv_label_set_text(l, text);
    return l;
}

lv_obj_t *ui_button(lv_obj_t *parent, const char *text, lv_color_t accent, int32_t w, int32_t h)
{
    lv_obj_t *b = lv_button_create(parent);
    lv_obj_remove_style_all(b);
    lv_obj_add_style(b, &st_btn, 0);
    lv_obj_add_style(b, &st_btn_pr, LV_STATE_PRESSED);
    lv_obj_set_style_border_color(b, accent, 0);
    lv_obj_set_size(b, w, h);
    lv_obj_t *l = ui_label(b, F_BODY, C_FG, text);
    lv_obj_center(l);
    return b;
}

lv_obj_t *ui_tag(lv_obj_t *parent, const char *text, lv_color_t color)
{
    lv_obj_t *l = lv_label_create(parent);
    lv_obj_add_style(l, &st_tag, 0);
    lv_obj_set_style_text_color(l, color, 0);
    lv_label_set_text(l, text);
    return l;
}
