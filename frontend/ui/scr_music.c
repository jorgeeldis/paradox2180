/* Paradox 2180 - music player (audio streamed from the phone or PC) */
#include "ui_internal.h"

#define MAX_TRACKS 16
#define EQ_BARS 9

static char titles[MAX_TRACKS][40];
static uint8_t n_tracks, cur;
static char m_title[48] = "Nothing playing", m_artist[48] = "Connect your music library";
static uint32_t m_dur, m_pos;
static bool m_playing;

static lv_obj_t *scr, *l_title, *l_artist, *bar, *l_pos, *l_dur, *btn_play, *list, *eq[EQ_BARS];
static lv_timer_t *eq_tmr;

static void deleted_cb(lv_event_t *e)
{
    if (lv_event_get_target_obj(e) != scr) return;
    if (eq_tmr) lv_timer_delete(eq_tmr);
    eq_tmr = NULL;
    scr = l_title = l_artist = bar = l_pos = l_dur = btn_play = list = NULL;
}

static void eq_tick(lv_timer_t *t)
{
    (void)t;
    for (int i = 0; i < EQ_BARS; i++)
        lv_obj_set_height(eq[i], m_playing ? (int32_t)lv_rand(14, 90) : 8);
}

static void play_cb(lv_event_t *e) { (void)e; ui_hal_music(m_playing ? UI_MUSIC_PAUSE : UI_MUSIC_PLAY, cur); }
static void prev_cb(lv_event_t *e) { (void)e; ui_hal_music(UI_MUSIC_PREV, cur); }
static void next_cb(lv_event_t *e) { (void)e; ui_hal_music(UI_MUSIC_NEXT, cur); }
static void track_cb(lv_event_t *e) { ui_hal_music(UI_MUSIC_SELECT, (uint8_t)(intptr_t)lv_event_get_user_data(e)); }

static void vol_cb(lv_event_t *e)
{
    ui_st.volume = (uint8_t)lv_slider_get_value(lv_event_get_target_obj(e));
    ui_hal_volume(ui_st.volume);
}

static lv_obj_t *round_btn(lv_obj_t *p, const char *sym, int32_t size, lv_color_t c, lv_event_cb_t cb)
{
    lv_obj_t *b = ui_button(p, sym, c, size, size);
    lv_obj_set_style_radius(b, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_text_font(lv_obj_get_child(b, 0), F_TITLE, 0);
    lv_obj_add_event_cb(b, cb, LV_EVENT_CLICKED, NULL);
    return b;
}

static void build_list(void)
{
    if (!scr) return;
    lv_obj_clean(list);
    for (uint8_t i = 0; i < n_tracks; i++) {
        lv_obj_t *b = lv_list_add_button(list, i == cur && m_playing ? LV_SYMBOL_PLAY : LV_SYMBOL_AUDIO, titles[i]);
        lv_obj_set_style_bg_color(b, i == cur ? C_PANEL2 : C_PANEL, 0);
        lv_obj_set_style_text_color(b, i == cur ? C_PINK : C_FG, 0);
        lv_obj_set_style_border_color(b, C_LINE, 0);
        lv_obj_t *lbl = lv_obj_get_child(b, 1);
        if (lbl) lv_label_set_long_mode(lbl, LV_LABEL_LONG_CLIP);
        lv_obj_add_event_cb(b, track_cb, LV_EVENT_CLICKED, (void *)(intptr_t)i);
    }
}

lv_obj_t *scr_music_create(void)
{
    lv_obj_t *body;
    scr = ui_page("MUSIC", C_PINK, &body);
    lv_obj_add_event_cb(scr, deleted_cb, LV_EVENT_DELETE, NULL);

    /* "album art": gradient tile with a live equalizer */
    lv_obj_t *art = lv_obj_create(body);
    lv_obj_remove_style_all(art);
    lv_obj_set_pos(art, 16, 16);
    lv_obj_set_size(art, 250, 250);
    lv_obj_set_style_radius(art, 18, 0);
    lv_obj_set_style_bg_opa(art, LV_OPA_COVER, 0);
    lv_obj_set_style_bg_color(art, lv_color_hex(0x3A1452), 0);
    lv_obj_set_style_bg_grad_color(art, lv_color_hex(0x0E3B5C), 0);
    lv_obj_set_style_bg_grad_dir(art, LV_GRAD_DIR_VER, 0);
    lv_obj_remove_flag(art, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_t *ic = ui_icon(art, ICON_MUSIC, 80, C_PINK);
    lv_obj_align(ic, LV_ALIGN_TOP_MID, 0, 30);
    for (int i = 0; i < EQ_BARS; i++) {
        eq[i] = lv_obj_create(art);
        lv_obj_remove_style_all(eq[i]);
        lv_obj_set_size(eq[i], 14, 8);
        lv_obj_set_style_radius(eq[i], 4, 0);
        lv_obj_set_style_bg_color(eq[i], i % 2 ? C_CYAN : C_PINK, 0);
        lv_obj_set_style_bg_opa(eq[i], LV_OPA_COVER, 0);
        lv_obj_align(eq[i], LV_ALIGN_BOTTOM_LEFT, 30 + i * 22, -24);
    }
    eq_tmr = lv_timer_create(eq_tick, 120, NULL);

    lv_obj_t *vt = ui_tag(body, "VOLUME", C_MUTED);
    lv_obj_set_pos(vt, 18, 292);
    lv_obj_t *vol = lv_slider_create(body);
    lv_obj_set_size(vol, 230, 12);
    lv_obj_set_pos(vol, 26, 326);
    lv_slider_set_value(vol, ui_st.volume, LV_ANIM_OFF);
    lv_obj_set_style_bg_color(vol, C_PANEL2, 0);
    lv_obj_set_style_bg_color(vol, C_PINK, LV_PART_INDICATOR);
    lv_obj_set_style_bg_color(vol, C_WHITE, LV_PART_KNOB);
    lv_obj_add_event_cb(vol, vol_cb, LV_EVENT_VALUE_CHANGED, NULL);

    /* now playing */
    l_title = ui_label(body, F_TITLE, C_FG, "");
    lv_obj_set_width(l_title, 490);
    lv_label_set_long_mode(l_title, LV_LABEL_LONG_DOT);
    lv_obj_set_pos(l_title, 292, 16);
    l_artist = ui_label(body, F_BODY, C_MUTED, "");
    lv_obj_set_pos(l_artist, 292, 50);

    bar = lv_bar_create(body);
    lv_obj_set_size(bar, 490, 8);
    lv_obj_set_pos(bar, 292, 88);
    lv_obj_set_style_bg_color(bar, C_PANEL2, 0);
    lv_obj_set_style_bg_color(bar, C_PINK, LV_PART_INDICATOR);
    l_pos = ui_label(body, F_SMALL, C_MUTED, "0:00");
    lv_obj_set_pos(l_pos, 292, 102);
    l_dur = ui_label(body, F_SMALL, C_MUTED, "0:00");
    lv_obj_align_to(l_dur, bar, LV_ALIGN_OUT_BOTTOM_RIGHT, 0, 6);

    lv_obj_t *bp = round_btn(body, LV_SYMBOL_PREV, 60, C_LINE, prev_cb);
    lv_obj_set_pos(bp, 420, 128);
    btn_play = round_btn(body, LV_SYMBOL_PLAY, 76, C_PINK, play_cb);
    lv_obj_set_pos(btn_play, 500, 120);
    lv_obj_t *bn = round_btn(body, LV_SYMBOL_NEXT, 60, C_LINE, next_cb);
    lv_obj_set_pos(bn, 596, 128);

    list = lv_list_create(body);
    lv_obj_set_pos(list, 292, 214);
    lv_obj_set_size(list, 492, 162);
    lv_obj_set_style_bg_color(list, C_PANEL, 0);
    lv_obj_set_style_border_color(list, C_LINE, 0);
    lv_obj_set_style_radius(list, 14, 0);
    lv_obj_set_style_pad_all(list, 4, 0);

    build_list();
    scr_music_refresh();
    return scr;
}

void scr_music_refresh(void)
{
    if (!scr) return;
    lv_label_set_text(l_title, m_title);
    lv_label_set_text(l_artist, m_artist);
    lv_bar_set_range(bar, 0, m_dur ? (int32_t)m_dur : 1);
    lv_bar_set_value(bar, (int32_t)m_pos, LV_ANIM_OFF);
    lv_label_set_text_fmt(l_pos, "%u:%02u", (unsigned)(m_pos / 60), (unsigned)(m_pos % 60));
    lv_label_set_text_fmt(l_dur, "%u:%02u", (unsigned)(m_dur / 60), (unsigned)(m_dur % 60));
    lv_obj_align_to(l_dur, bar, LV_ALIGN_OUT_BOTTOM_RIGHT, 0, 6);
    lv_label_set_text(lv_obj_get_child(btn_play, 0), m_playing ? LV_SYMBOL_PAUSE : LV_SYMBOL_PLAY);
}

/* ---- public API (called by the backend / simulator) ---- */

void ui_music_set_playlist(const char *const *t, uint8_t count)
{
    n_tracks = count > MAX_TRACKS ? MAX_TRACKS : count;
    for (uint8_t i = 0; i < n_tracks; i++) snprintf(titles[i], sizeof titles[i], "%s", t[i]);
    build_list();
}

void ui_music_now_playing(uint8_t index, const char *title, const char *artist, uint32_t duration_s)
{
    cur = index;
    snprintf(m_title, sizeof m_title, "%s", title);
    snprintf(m_artist, sizeof m_artist, "%s", artist);
    m_dur = duration_s;
    m_pos = 0;
    build_list();
    scr_music_refresh();
}

void ui_music_state(bool playing, uint32_t position_s)
{
    bool changed = playing != m_playing;
    m_playing = playing;
    m_pos = position_s;
    if (changed) build_list();
    scr_music_refresh();
}
