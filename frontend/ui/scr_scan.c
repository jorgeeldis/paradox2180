/* Paradox 2180 - scan: live camera with hazard detection boxes */
#include "ui_internal.h"
void lv_image_cache_drop(const void *src);   /* LVGL public API, not in lvgl.h */

#define VIEW_W 480
#define VIEW_H 360
#define MAX_BOXES 8

static lv_obj_t *scr, *view, *img, *scanline, *boxes[MAX_BOXES], *box_lbl[MAX_BOXES];
static lv_obj_t *l_cnt[UI_DET_CLASS_COUNT], *l_last, *l_npu, *b_light_lbl;
static lv_image_dsc_t frame_dsc;
static uint8_t seen[UI_DET_CLASS_COUNT];

static void deleted_cb(lv_event_t *e)
{
    if (lv_event_get_target_obj(e) != scr) return;
    scr = view = img = scanline = l_last = l_npu = b_light_lbl = NULL;
    memset(boxes, 0, sizeof boxes);
}

/* placeholder "camera" background until real frames arrive */
static void view_draw_cb(lv_event_t *e)
{
    lv_obj_t *o = lv_event_get_target_obj(e);
    lv_layer_t *layer = lv_event_get_layer(e);
    lv_area_t a;
    lv_obj_get_coords(o, &a);
    lv_draw_line_dsc_t d;
    lv_draw_line_dsc_init(&d);
    d.color = C_CYAN;
    d.opa = LV_OPA_10;
    d.width = 1;
    for (int32_t x = a.x1; x <= a.x2; x += UI_S(40)) {
        d.p1.x = x; d.p1.y = a.y1; d.p2.x = x; d.p2.y = a.y2;
        lv_draw_line(layer, &d);
    }
    for (int32_t y = a.y1; y <= a.y2; y += UI_S(40)) {
        d.p1.x = a.x1; d.p1.y = y; d.p2.x = a.x2; d.p2.y = y;
        lv_draw_line(layer, &d);
    }
    /* corner brackets */
    d.color = C_GLOW;
    d.opa = LV_OPA_COVER;
    d.width = UI_S(3);
    const int32_t L = UI_S(26), m = UI_S(10);
    int32_t xs[2] = { a.x1 + m, a.x2 - m }, ys[2] = { a.y1 + m, a.y2 - m };
    for (int i = 0; i < 2; i++)
        for (int j = 0; j < 2; j++) {
            int32_t sx = i ? -1 : 1, sy = j ? -1 : 1;
            d.p1.x = xs[i]; d.p1.y = ys[j]; d.p2.x = xs[i] + sx * L; d.p2.y = ys[j];
            lv_draw_line(layer, &d);
            d.p2.x = xs[i]; d.p2.y = ys[j] + sy * L;
            lv_draw_line(layer, &d);
        }
}

static void scan_anim_cb(void *o, int32_t v) { lv_obj_set_y(o, v); }

static void photo_cb(lv_event_t *e) { (void)e; ui_button_pressed(UI_BTN_R); }
static void light_cb(lv_event_t *e) { (void)e; ui_flash_toggle(); }

lv_obj_t *scr_scan_create(void)
{
    lv_obj_t *body;
    scr = ui_page("HAZARD SCAN", C_CYAN, &body);
    lv_obj_add_event_cb(scr, deleted_cb, LV_EVENT_DELETE, NULL);

    view = lv_obj_create(body);
    lv_obj_remove_style_all(view);
    lv_obj_set_pos(view, 16, 16);
    lv_obj_set_size(view, VIEW_W, VIEW_H);
    lv_obj_set_style_radius(view, 12, 0);
    /* No clip_corner: rounded clipping makes LVGL render every child of the
     * view through an extra 480x360 layer each frame, which on the board
     * caused nearby labels to flicker once live video was drawn here. */
    lv_obj_set_style_bg_opa(view, LV_OPA_COVER, 0);
    lv_obj_set_style_bg_color(view, lv_color_hex(0x0B1830), 0);
    lv_obj_set_style_bg_grad_color(view, lv_color_hex(0x1A1436), 0);
    lv_obj_set_style_bg_grad_dir(view, LV_GRAD_DIR_VER, 0);
    lv_obj_set_style_border_width(view, 1, 0);
    lv_obj_set_style_border_color(view, C_LINE, 0);
    lv_obj_remove_flag(view, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(view, view_draw_cb, LV_EVENT_DRAW_MAIN_END, NULL);

    img = lv_image_create(view);
    lv_obj_add_flag(img, LV_OBJ_FLAG_HIDDEN);
    lv_obj_center(img);

    lv_obj_t *live = ui_tag(view, LV_SYMBOL_BULLET " LIVE", C_RED);
    lv_obj_align(live, LV_ALIGN_TOP_RIGHT, -16, 14);

    scanline = lv_obj_create(view);
    lv_obj_remove_style_all(scanline);
    lv_obj_set_size(scanline, VIEW_W, 2);
    lv_obj_set_style_bg_color(scanline, C_CYAN, 0);
    lv_obj_set_style_bg_opa(scanline, LV_OPA_60, 0);
    lv_obj_set_style_shadow_color(scanline, C_CYAN, 0);
    lv_obj_set_style_shadow_width(scanline, 16, 0);
    lv_anim_t a;
    lv_anim_init(&a);
    lv_anim_set_var(&a, scanline);
    lv_anim_set_values(&a, 0, VIEW_H - 2);
    lv_anim_set_duration(&a, 2200);
    lv_anim_set_reverse_duration(&a, 2200);
    lv_anim_set_repeat_count(&a, LV_ANIM_REPEAT_INFINITE);
    lv_anim_set_exec_cb(&a, scan_anim_cb);
    lv_anim_start(&a);

    for (int i = 0; i < MAX_BOXES; i++) {
        boxes[i] = lv_obj_create(view);
        lv_obj_remove_style_all(boxes[i]);
        lv_obj_set_style_border_width(boxes[i], 3, 0);
        lv_obj_set_style_radius(boxes[i], 4, 0);
        lv_obj_set_style_bg_opa(boxes[i], LV_OPA_10, 0);
        lv_obj_add_flag(boxes[i], LV_OBJ_FLAG_HIDDEN);
        lv_obj_remove_flag(boxes[i], LV_OBJ_FLAG_CLICKABLE);
        box_lbl[i] = ui_label(boxes[i], F_SMALL, C_BG, "");
        lv_obj_set_style_bg_opa(box_lbl[i], LV_OPA_COVER, 0);
        lv_obj_set_style_pad_hor(box_lbl[i], 6, 0);
        lv_obj_set_style_pad_ver(box_lbl[i], 2, 0);
        lv_obj_align(box_lbl[i], LV_ALIGN_TOP_LEFT, -3, -3);
    }

    /* ---- right panel ---- */
    lv_obj_t *p = ui_card(body, 512, 16, 272, VIEW_H);
    ui_tag(p, "IN VIEW", C_MUTED);
    for (int c = 0; c < UI_DET_CLASS_COUNT; c++) {
        lv_obj_t *dot = lv_obj_create(p);
        lv_obj_remove_style_all(dot);
        lv_obj_set_size(dot, 12, 12);
        lv_obj_set_style_radius(dot, 3, 0);
        lv_obj_set_style_bg_color(dot, UI_DET_COLORS[c], 0);
        lv_obj_set_style_bg_opa(dot, LV_OPA_COVER, 0);
        lv_obj_set_pos(dot, 0, 34 + c * 30);
        lv_obj_t *n = ui_label(p, F_BODY, C_FG, UI_DET_NAMES[c]);
        lv_obj_set_pos(n, 22, 30 + c * 30);
        l_cnt[c] = ui_label(p, F_BODY, UI_DET_COLORS[c], "0");
        lv_obj_set_pos(l_cnt[c], 200, 30 + c * 30);
    }
    l_last = ui_label(p, F_MED, C_FG, "Point the camera ahead");
    lv_obj_set_width(l_last, 240);
    lv_obj_set_pos(l_last, 0, 132);
    l_npu = ui_label(p, F_SMALL, C_MUTED, "Ethos-U55 NPU  /  -- ms");
    lv_obj_set_pos(l_npu, 0, 196);

    lv_obj_t *bp = ui_button(p, LV_SYMBOL_IMAGE "  PHOTO", C_BTN_R, 116, 56);
    lv_obj_align(bp, LV_ALIGN_BOTTOM_LEFT, 0, 0);
    lv_obj_add_event_cb(bp, photo_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_t *bl = ui_button(p, "LIGHT", C_BTN_G, 116, 56);
    lv_obj_align(bl, LV_ALIGN_BOTTOM_RIGHT, 0, 0);
    lv_obj_add_event_cb(bl, light_cb, LV_EVENT_CLICKED, NULL);
    b_light_lbl = lv_obj_get_child(bl, 0);

    memset(seen, 0, sizeof seen);
    return scr;
}

void scr_scan_show(const ui_det_t *d, uint8_t n, uint16_t ms)
{
    if (!scr) return;
    uint8_t shown = 0;
    const ui_det_t *best = NULL;
    memset(seen, 0, sizeof seen);
    for (uint8_t i = 0; i < n && shown < MAX_BOXES; i++) {
        if (d[i].cls >= UI_DET_CLASS_COUNT) continue;
        lv_obj_t *b = boxes[shown];
        lv_color_t c = UI_DET_COLORS[d[i].cls];
        lv_obj_set_pos(b, d[i].x * VIEW_W / UI_CAM_W, d[i].y * VIEW_H / UI_CAM_H);
        lv_obj_set_size(b, d[i].w * VIEW_W / UI_CAM_W, d[i].h * VIEW_H / UI_CAM_H);
        lv_obj_set_style_border_color(b, c, 0);
        lv_obj_set_style_bg_color(b, c, 0);
        lv_obj_set_style_bg_color(box_lbl[shown], c, 0);
        lv_label_set_text_fmt(box_lbl[shown], "%s %u%%", UI_DET_NAMES[d[i].cls], d[i].score);
        lv_obj_remove_flag(b, LV_OBJ_FLAG_HIDDEN);
        seen[d[i].cls]++;
        if (!best || d[i].cls > best->cls || (d[i].cls == best->cls && d[i].score > best->score)) best = &d[i];
        shown++;
    }
    for (uint8_t i = shown; i < MAX_BOXES; i++) lv_obj_add_flag(boxes[i], LV_OBJ_FLAG_HIDDEN);

    if (best) {
        lv_label_set_text_fmt(l_last, "%s\n%u%% confidence", UI_DET_NAMES[best->cls], best->score);
        lv_obj_set_style_text_color(l_last, UI_DET_COLORS[best->cls], 0);
    } else {
        lv_label_set_text(l_last, "Area clear");
        lv_obj_set_style_text_color(l_last, C_GLOW, 0);
    }
    for (int c = 0; c < UI_DET_CLASS_COUNT; c++) lv_label_set_text_fmt(l_cnt[c], "%u", seen[c]);
    lv_label_set_text_fmt(l_npu, "Ethos-U55 NPU  /  %u ms", ms);
    lv_label_set_text(b_light_lbl, ui_st.flash_on ? "LIGHT ON" : "LIGHT");
}

void scr_scan_frame(const uint8_t *rgb565, uint16_t w, uint16_t h)
{
    if (!scr || !rgb565) return;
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
    lv_image_set_scale_x(img, (uint32_t)(256 * UI_SX(VIEW_W) / w));   /* fill the view on any panel */
    lv_image_set_scale_y(img, (uint32_t)(256 * UI_SY(VIEW_H) / h));
    lv_obj_remove_flag(img, LV_OBJ_FLAG_HIDDEN);
}
