/* Paradox 2180 - chess rules: legal move generation, check, mate and stalemate */
#include "chess.h"
#include <string.h>

#define ROW(s) ((s) / 8)
#define COL(s) ((s) % 8)
#define ON(r, c) ((r) >= 0 && (r) < 8 && (c) >= 0 && (c) < 8)
#define SGN(v) ((v) > 0 ? 1 : ((v) < 0 ? -1 : 0))
#define ABS(v) ((v) < 0 ? -(v) : (v))

static const int8_t KN[8][2] = { {-2,-1},{-2,1},{-1,-2},{-1,2},{1,-2},{1,2},{2,-1},{2,1} };
static const int8_t KG[8][2] = { {-1,-1},{-1,0},{-1,1},{0,-1},{0,1},{1,-1},{1,0},{1,1} };
static const int8_t DG[4][2] = { {-1,-1},{-1,1},{1,-1},{1,1} };
static const int8_t OR[4][2] = { {-1,0},{1,0},{0,-1},{0,1} };

void chess_reset(chess_pos_t *p)
{
    static const int8_t back[8] = { CH_R, CH_N, CH_B, CH_Q, CH_K, CH_B, CH_N, CH_R };
    memset(p, 0, sizeof *p);
    for (int c = 0; c < 8; c++) {
        p->sq[c] = (int8_t)-back[c];
        p->sq[8 + c] = -CH_P;
        p->sq[48 + c] = CH_P;
        p->sq[56 + c] = back[c];
    }
    p->side = 1;
    p->castle = 0x0F;
    p->ep = -1;
    p->last_from = p->last_to = -1;
}

int chess_king_square(const chess_pos_t *p, int8_t side)
{
    for (int s = 0; s < 64; s++) if (p->sq[s] == side * CH_K) return s;
    return -1;
}

/* is square 's' attacked by 'by' (+1 white / -1 black)? */
static bool attacked(const chess_pos_t *p, int s, int8_t by)
{
    int r = ROW(s), c = COL(s);
    /* pawns: a white pawn attacks upwards, so it sits one row below */
    int pr = r + (by > 0 ? 1 : -1);
    for (int dc = -1; dc <= 1; dc += 2)
        if (ON(pr, c + dc) && p->sq[pr * 8 + c + dc] == by * CH_P) return true;
    for (int i = 0; i < 8; i++) {
        int nr = r + KN[i][0], nc = c + KN[i][1];
        if (ON(nr, nc) && p->sq[nr * 8 + nc] == by * CH_N) return true;
        nr = r + KG[i][0]; nc = c + KG[i][1];
        if (ON(nr, nc) && p->sq[nr * 8 + nc] == by * CH_K) return true;
    }
    for (int i = 0; i < 4; i++) {
        for (int k = 1; k < 8; k++) {
            int nr = r + DG[i][0] * k, nc = c + DG[i][1] * k;
            if (!ON(nr, nc)) break;
            int8_t q = p->sq[nr * 8 + nc];
            if (q) { if (q == by * CH_B || q == by * CH_Q) return true; break; }
        }
        for (int k = 1; k < 8; k++) {
            int nr = r + OR[i][0] * k, nc = c + OR[i][1] * k;
            if (!ON(nr, nc)) break;
            int8_t q = p->sq[nr * 8 + nc];
            if (q) { if (q == by * CH_R || q == by * CH_Q) return true; break; }
        }
    }
    return false;
}

static void apply(chess_pos_t *p, int from, int to)
{
    int8_t pc = p->sq[from], side = SGN(pc), kind = (int8_t)ABS(pc);

    if (kind == CH_P && to == p->ep) p->sq[to + (side > 0 ? 8 : -8)] = CH_EMPTY;   /* en passant */
    if (kind == CH_K && ABS(to - from) == 2) {                                        /* castling */
        int rf = to > from ? from + 3 : from - 4, rt = to > from ? from + 1 : from - 1;
        p->sq[rt] = p->sq[rf];
        p->sq[rf] = CH_EMPTY;
    }
    p->sq[to] = pc;
    p->sq[from] = CH_EMPTY;
    if (kind == CH_P && (ROW(to) == 0 || ROW(to) == 7)) p->sq[to] = (int8_t)(side * CH_Q);

    p->ep = (kind == CH_P && ABS(to - from) == 16) ? (int8_t)((from + to) / 2) : -1;

    if (kind == CH_K) p->castle &= side > 0 ? 0x0C : 0x03;
    if (from == 63 || to == 63) p->castle &= ~0x01;
    if (from == 56 || to == 56) p->castle &= ~0x02;
    if (from == 7 || to == 7)   p->castle &= ~0x04;
    if (from == 0 || to == 0)   p->castle &= ~0x08;

    p->side = (int8_t)-p->side;
    p->last_from = (int8_t)from;
    p->last_to = (int8_t)to;
}

static int pseudo(const chess_pos_t *p, int from, int8_t *out)
{
    int n = 0;
    int8_t pc = p->sq[from], side = SGN(pc), kind = (int8_t)ABS(pc);
    int r = ROW(from), c = COL(from);
#define ADD(s) (out[n++] = (int8_t)(s))
#define FOE(s) (p->sq[s] && SGN(p->sq[s]) == -side)

    switch (kind) {
    case CH_P: {
        int d = side > 0 ? -1 : 1, start = side > 0 ? 6 : 1;
        if (ON(r + d, c) && !p->sq[(r + d) * 8 + c]) {
            ADD((r + d) * 8 + c);
            if (r == start && !p->sq[(r + 2 * d) * 8 + c]) ADD((r + 2 * d) * 8 + c);
        }
        for (int dc = -1; dc <= 1; dc += 2) {
            if (!ON(r + d, c + dc)) continue;
            int t = (r + d) * 8 + c + dc;
            if (FOE(t) || t == p->ep) ADD(t);
        }
        break;
    }
    case CH_N:
    case CH_K:
        for (int i = 0; i < 8; i++) {
            int nr = r + (kind == CH_N ? KN[i][0] : KG[i][0]), nc = c + (kind == CH_N ? KN[i][1] : KG[i][1]);
            if (ON(nr, nc) && (!p->sq[nr * 8 + nc] || FOE(nr * 8 + nc))) ADD(nr * 8 + nc);
        }
        if (kind == CH_K && from == (side > 0 ? 60 : 4) && !attacked(p, from, (int8_t)-side)) {
            uint8_t ks = side > 0 ? 0x01 : 0x04, qs = side > 0 ? 0x02 : 0x08;
            if ((p->castle & ks) && !p->sq[from + 1] && !p->sq[from + 2] &&
                !attacked(p, from + 1, (int8_t)-side) && !attacked(p, from + 2, (int8_t)-side))
                ADD(from + 2);
            if ((p->castle & qs) && !p->sq[from - 1] && !p->sq[from - 2] && !p->sq[from - 3] &&
                !attacked(p, from - 1, (int8_t)-side) && !attacked(p, from - 2, (int8_t)-side))
                ADD(from - 2);
        }
        break;
    default: {
        bool diag = kind == CH_B || kind == CH_Q, ortho = kind == CH_R || kind == CH_Q;
        for (int i = 0; i < 4; i++)
            for (int t = 0; t < 2; t++) {
                if ((t == 0 && !diag) || (t == 1 && !ortho)) continue;
                const int8_t *dir = t == 0 ? DG[i] : OR[i];
                for (int k = 1; k < 8; k++) {
                    int nr = r + dir[0] * k, nc = c + dir[1] * k;
                    if (!ON(nr, nc)) break;
                    int s = nr * 8 + nc;
                    if (!p->sq[s]) { ADD(s); continue; }
                    if (FOE(s)) ADD(s);
                    break;
                }
            }
    }
    }
#undef ADD
#undef FOE
    return n;
}

int chess_legal_targets(const chess_pos_t *p, int from, int8_t to[28])
{
    if (from < 0 || from > 63 || !p->sq[from] || SGN(p->sq[from]) != p->side) return 0;
    int8_t cand[32];
    int n = pseudo(p, from, cand), k = 0;
    for (int i = 0; i < n && k < 28; i++) {
        chess_pos_t q = *p;
        apply(&q, from, cand[i]);
        if (!attacked(&q, chess_king_square(&q, p->side), (int8_t)-p->side)) to[k++] = cand[i];
    }
    return k;
}

bool chess_move(chess_pos_t *p, int from, int to)
{
    int8_t t[28];
    int n = chess_legal_targets(p, from, t);
    for (int i = 0; i < n; i++)
        if (t[i] == to) { apply(p, from, to); return true; }
    return false;
}

chess_status_t chess_status(const chess_pos_t *p)
{
    bool check = attacked(p, chess_king_square(p, p->side), (int8_t)-p->side);
    int8_t t[28];
    for (int s = 0; s < 64; s++)
        if (p->sq[s] && SGN(p->sq[s]) == p->side && chess_legal_targets(p, s, t)) return check ? CH_CHECK : CH_PLAYING;
    return check ? CH_MATE : CH_STALEMATE;
}

void chess_apply(chess_pos_t *p, int from, int to) { apply(p, from, to); }

bool chess_in_check(const chess_pos_t *p)
{
    int k = chess_king_square(p, p->side);
    return k >= 0 && attacked(p, k, (int8_t)-p->side);
}
