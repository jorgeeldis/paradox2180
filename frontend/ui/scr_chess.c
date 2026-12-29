/* Paradox 2180 - chess: two players on one screen, or you (white) against the AI (black) */
#include "ui_internal.h"
#include "chess_ai.h"
#include "chess_pieces.h"

#define SQ 46
#define BOARD (SQ * 8)
#define MAX_UNDO 200

static chess_pos_t pos;
static chess_pos_t undo[MAX_UNDO];
static uint16_t n_undo;
static bool started;
static int sel = -1;
static int8_t targets[28];
static int n_targets;
static uint8_t captured_w, captured_b;   /* pieces each side has taken */

static lv_obj_t *scr, *board, *l_turn, *l_status, *l_capt, *l_mode, *t_mode;

/* 0 = two players, 1..3 = against the AI at AI_EASY..AI_HARD */
static uint8_t mode;
static bool    thinking;
static const char *const MODE_NAME[4] = { "MODE: 2 PLAYERS", "MODE: VS AI (EASY)", "MODE: VS AI (NORMAL)", "MODE: VS AI (HARD)" };
static void refresh(void);
static bool ai_turn(void) { return mode && pos.side < 0; }

static void deleted_cb(lv_event_t *e)
{
    if (lv_event_get_target_obj(e) == scr) scr = board = l_turn = l_status = l_capt = l_mode = t_mode = NULL;
}



static void draw_cb(lv_event_t *e)
{
    lv_layer_t *layer = lv_event_get_layer(e);
    lv_area_t a;
    lv_obj_get_coords(board, &a);
    int king_in_check = -1;
    chess_status_t st = chess_status(&pos);
    if (st == CH_CHECK || st == CH_MATE) king_in_check = chess_king_square(&pos, pos.side);

    lv_draw_rect_dsc_t rd;
    lv_draw_label_dsc_t ld;
    const int32_t sq = lv_area_get_width(&a) / 8;          /* panel pixels */
    const int32_t pp = UI_S(CHESS_PIECE_PX);                /* piece size on this panel */
    for (int s = 0; s < 64; s++) {
        int r = s / 8, c = s % 8;
        lv_area_t q = { a.x1 + c * sq, a.y1 + r * sq, a.x1 + c * sq + sq - 1, a.y1 + r * sq + sq - 1 };
        lv_draw_rect_dsc_init(&rd);
        rd.bg_color = ((r + c) & 1) ? lv_color_hex(0x121A24) : lv_color_hex(0x223142);
        if (s == pos.last_from || s == pos.last_to) rd.bg_color = lv_color_mix(C_AMBER, rd.bg_color, LV_OPA_30);
        if (s == sel) rd.bg_color = lv_color_mix(C_CYAN, rd.bg_color, LV_OPA_50);
        if (s == king_in_check) rd.bg_color = lv_color_mix(C_RED, rd.bg_color, LV_OPA_60);
        lv_draw_rect(layer, &rd, &q);

        for (int i = 0; i < n_targets; i++) {
            if (targets[i] != s) continue;
            lv_draw_rect_dsc_init(&rd);
            rd.radius = LV_RADIUS_CIRCLE;
            if (pos.sq[s]) {        /* capture: ring */
                rd.bg_opa = LV_OPA_TRANSP;
                rd.border_color = C_GLOW;
                rd.border_width = UI_S(3);
                lv_area_t ring = { q.x1 + UI_S(2), q.y1 + UI_S(2), q.x2 - UI_S(2), q.y2 - UI_S(2) };
                lv_draw_rect(layer, &rd, &ring);
            } else {
                rd.bg_color = C_GLOW;
                rd.bg_opa = LV_OPA_70;
                const int32_t d6 = UI_S(6);
                lv_area_t dot = { q.x1 + sq / 2 - d6, q.y1 + sq / 2 - d6, q.x1 + sq / 2 + d6, q.y1 + sq / 2 + d6 };
                lv_draw_rect(layer, &rd, &dot);
            }
        }

        int8_t pc = pos.sq[s];
        if (!pc) continue;
        lv_draw_image_dsc_t id;
        lv_draw_image_dsc_init(&id);
        id.src = pc > 0 ? &chess_piece_w[pc] : &chess_piece_b[-pc];
        /* The bitmaps are CHESS_PIECE_PX; on a bigger panel the GPU scales them
         * about their centre to pp. */
        int32_t off = (sq - CHESS_PIECE_PX) / 2;
        lv_area_t ia = { q.x1 + off, q.y1 + off, q.x1 + off + CHESS_PIECE_PX - 1, q.y1 + off + CHESS_PIECE_PX - 1 };
        if (pp != CHESS_PIECE_PX) {
            id.scale_x = id.scale_y = (int32_t)(256 * pp / CHESS_PIECE_PX);
            id.pivot.x = CHESS_PIECE_PX / 2;
            id.pivot.y = CHESS_PIECE_PX / 2;
        }
        lv_draw_image(layer, &id, &ia);
    }

    /* coordinates */
    for (int i = 0; i < 8; i++) {
        char f[2] = { (char)('a' + i), 0 }, rk[2] = { (char)('8' - i), 0 };
        lv_draw_label_dsc_init(&ld);
        ld.font = F_SMALL;
        ld.color = C_MUTED;
        ld.text = f;
        ld.text_local = 1;
        lv_area_t fa = { a.x1 + i * sq + sq - UI_S(11), a.y2 - UI_S(16), a.x1 + i * sq + sq - 1, a.y2 };
        lv_draw_label(layer, &ld, &fa);
        ld.text = rk;
        lv_area_t ra = { a.x1 + UI_S(2), a.y1 + i * sq + 1, a.x1 + UI_S(12), a.y1 + i * sq + UI_S(17) };
        lv_draw_label(layer, &ld, &ra);
    }
}

static void refresh(void)
{
    if (!scr) return;
    chess_status_t st = chess_status(&pos);
    bool white = pos.side > 0;
    if (mode) lv_label_set_text(l_turn, white ? "YOUR MOVE" : "PARADOX...");
    else      lv_label_set_text(l_turn, white ? "WHITE TO MOVE" : "BLACK TO MOVE");
    lv_obj_set_style_text_color(l_turn, white ? C_FG : C_GLOW, 0);
    switch (st) {
    case CH_CHECK: lv_label_set_text(l_status, "Check!"); lv_obj_set_style_text_color(l_status, C_RED, 0); break;
    case CH_MATE:
        if (mode) lv_label_set_text(l_status, white ? "Checkmate\nParadox wins" : "Checkmate\nYou win!");
        else      lv_label_set_text_fmt(l_status, "Checkmate\n%s wins", white ? "Black" : "White");
        lv_obj_set_style_text_color(l_status, C_AMBER, 0);
        lv_label_set_text(l_turn, "GAME OVER");
        break;
    case CH_STALEMATE:
        lv_label_set_text(l_status, "Stalemate\nIt's a draw");
        lv_obj_set_style_text_color(l_status, C_AMBER, 0);
        lv_label_set_text(l_turn, "GAME OVER");
        break;
    default:
        lv_label_set_text(l_status, thinking ? "Paradox is thinking" : "Tap a piece, then\nwhere it should go");
        lv_obj_set_style_text_color(l_status, thinking ? C_VIOLET : C_MUTED, 0);
    }
    lv_label_set_text(l_mode, MODE_NAME[mode]);
    lv_label_set_text(t_mode, mode ? "VS PARADOX AI" : "TWO PLAYERS");
    lv_label_set_text_fmt(l_capt, "White took %u  /  Black took %u", captured_w, captured_b);
    lv_obj_invalidate(board);
}

/* Plays a legal move and keeps undo history and capture counts. */
static void play(int from, int to)
{
    if (n_undo < MAX_UNDO) undo[n_undo++] = pos;
    bool capture = pos.sq[to] != 0 || (to == pos.ep && (pos.sq[from] == CH_P || pos.sq[from] == -CH_P));
    if (capture) { if (pos.side > 0) captured_w++; else captured_b++; }
    chess_move(&pos, from, to);
}

static void ai_cb(lv_timer_t *t)
{
    (void)t;
    int f, to;
    if (ai_turn() && chess_ai_pick(&pos, (chess_ai_level_t)(mode - 1), &f, &to)) play(f, to);
    thinking = false;
    refresh();
}

/* Lets the screen show "thinking" before the (blocking) search runs. */
static void ai_schedule(void)
{
    chess_status_t st = chess_status(&pos);
    if (!ai_turn() || thinking || st == CH_MATE || st == CH_STALEMATE) return;
    thinking = true;
    lv_timer_t *t = lv_timer_create(ai_cb, 80, NULL);
    lv_timer_set_repeat_count(t, 1);
}

static void board_cb(lv_event_t *e)
{
    (void)e;
    lv_point_t pt;
    lv_indev_get_point(lv_indev_active(), &pt);
    lv_area_t a;
    lv_obj_get_coords(board, &a);
    const int32_t sq = lv_area_get_width(&a) / 8;
    int c = (pt.x - a.x1) / sq, r = (pt.y - a.y1) / sq;
    if (c < 0 || c > 7 || r < 0 || r > 7) return;
    int s = r * 8 + c;

    if (thinking || ai_turn()) return;          /* the AI is playing black */
    if (sel >= 0) {
        for (int i = 0; i < n_targets; i++) {
            if (targets[i] != s) continue;
            play(sel, s);
            sel = -1;
            n_targets = 0;
            ai_schedule();
            refresh();
            return;
        }
    }
    if (pos.sq[s] && (pos.sq[s] > 0) == (pos.side > 0)) {
        sel = s;
        n_targets = chess_legal_targets(&pos, s, targets);
    } else {
        sel = -1;
        n_targets = 0;
    }
    refresh();
}

static void new_cb(lv_event_t *e)
{
    (void)e;
    if (thinking) return;
    chess_reset(&pos);
    n_undo = 0;
    captured_w = captured_b = 0;
    sel = -1;
    n_targets = 0;
    refresh();
}

static void undo_one(void)
{
    chess_pos_t prev = undo[--n_undo];
    int moved = 0, now = 0;
    for (int s = 0; s < 64; s++) { if (prev.sq[s]) moved++; if (pos.sq[s]) now++; }
    if (moved > now) { if (prev.side > 0) captured_w--; else captured_b--; }
    pos = prev;
}

static void undo_cb(lv_event_t *e)
{
    (void)e;
    if (!n_undo || thinking) return;
    undo_one();
    if (mode && pos.side < 0 && n_undo) undo_one();   /* take back the AI's reply too */
    sel = -1;
    n_targets = 0;
    refresh();
}

static void mode_cb(lv_event_t *e)
{
    (void)e;
    if (thinking) return;
    mode = (uint8_t)((mode + 1U) % 4U);
    sel = -1;
    n_targets = 0;
    ai_schedule();               /* if it is black's turn, the AI takes over */
    refresh();
}

lv_obj_t *scr_chess_create(void)
{
    if (!started) { chess_reset(&pos); started = true; }
    lv_obj_t *body;
    scr = ui_page("CHESS", C_VIOLET, &body);
    lv_obj_add_event_cb(scr, deleted_cb, LV_EVENT_DELETE, NULL);

    board = lv_obj_create(body);
    lv_obj_remove_style_all(board);
    lv_obj_set_pos(board, 16, 10);
    lv_obj_set_size(board, BOARD, BOARD);
    lv_obj_set_style_outline_width(board, 2, 0);
    lv_obj_set_style_outline_color(board, C_VIOLET, 0);
    lv_obj_set_style_outline_pad(board, 3, 0);
    lv_obj_add_flag(board, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_USER_1);   /* tap sound */
    lv_obj_add_event_cb(board, draw_cb, LV_EVENT_DRAW_MAIN, NULL);
    lv_obj_add_event_cb(board, board_cb, LV_EVENT_CLICKED, NULL);

    lv_obj_t *p = ui_card(body, 404, 10, 380, BOARD);
    t_mode = ui_tag(p, "", C_MUTED);
    l_turn = ui_label(p, F_TITLE, C_FG, "");
    lv_obj_set_style_text_letter_space(l_turn, 2, 0);
    lv_obj_set_pos(l_turn, 0, 30);
    l_status = ui_label(p, F_MED, C_MUTED, "");
    lv_obj_set_pos(l_status, 0, 76);
    l_capt = ui_label(p, F_SMALL, C_MUTED, "");
    lv_obj_set_pos(l_capt, 0, 150);
    lv_obj_t *hint = ui_label(p, F_SMALL, C_MUTED, "Play a friend, or take on Paradox as white.");
    lv_obj_set_pos(hint, 0, 176);
    lv_obj_t *bm = ui_button(p, "", C_VIOLET, 348, 48);
    lv_obj_set_pos(bm, 0, 212);
    lv_obj_add_event_cb(bm, mode_cb, LV_EVENT_CLICKED, NULL);
    l_mode = lv_obj_get_child(bm, 0);

    lv_obj_t *bu = ui_button(p, LV_SYMBOL_LEFT "  UNDO", C_LINE, 166, 56);
    lv_obj_align(bu, LV_ALIGN_BOTTOM_LEFT, 0, 0);
    lv_obj_add_event_cb(bu, undo_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_t *bn = ui_button(p, LV_SYMBOL_REFRESH "  NEW GAME", C_VIOLET, 166, 56);
    lv_obj_align(bn, LV_ALIGN_BOTTOM_RIGHT, 0, 0);
    lv_obj_add_event_cb(bn, new_cb, LV_EVENT_CLICKED, NULL);

    sel = -1;
    n_targets = 0;
    ai_schedule();
    refresh();
    return scr;
}
