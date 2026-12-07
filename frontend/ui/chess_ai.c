/* Paradox 2180 - small chess AI (see chess_ai.h). Written from scratch. */
#include "chess_ai.h"

#include <string.h>

#define INF         1000000
#define MATE        100000
#define MAX_MOVES   128
#define MAX_PLY     32
#define Q_MAX_DEPTH 6

typedef struct { int8_t from, to; int16_t order; } move_t;

/* ---- evaluation ---------------------------------------------------------- */
static const int VAL[7] = { 0, 100, 320, 330, 500, 900, 0 };

/* Piece-square tables from white's point of view, a8 = index 0. */
static const int8_t PST_P[64] = {
     0,  0,  0,  0,  0,  0,  0,  0,
    50, 50, 50, 50, 50, 50, 50, 50,
    10, 10, 20, 30, 30, 20, 10, 10,
     5,  5, 10, 25, 25, 10,  5,  5,
     0,  0,  0, 20, 20,  0,  0,  0,
     5, -5,-10,  0,  0,-10, -5,  5,
     5, 10, 10,-20,-20, 10, 10,  5,
     0,  0,  0,  0,  0,  0,  0,  0 };
static const int8_t PST_N[64] = {
   -50,-40,-30,-30,-30,-30,-40,-50,
   -40,-20,  0,  0,  0,  0,-20,-40,
   -30,  0, 10, 15, 15, 10,  0,-30,
   -30,  5, 15, 20, 20, 15,  5,-30,
   -30,  0, 15, 20, 20, 15,  0,-30,
   -30,  5, 10, 15, 15, 10,  5,-30,
   -40,-20,  0,  5,  5,  0,-20,-40,
   -50,-40,-30,-30,-30,-30,-40,-50 };
static const int8_t PST_B[64] = {
   -20,-10,-10,-10,-10,-10,-10,-20,
   -10,  0,  0,  0,  0,  0,  0,-10,
   -10,  0,  5, 10, 10,  5,  0,-10,
   -10,  5,  5, 10, 10,  5,  5,-10,
   -10,  0, 10, 10, 10, 10,  0,-10,
   -10, 10, 10, 10, 10, 10, 10,-10,
   -10,  5,  0,  0,  0,  0,  5,-10,
   -20,-10,-10,-10,-10,-10,-10,-20 };
static const int8_t PST_R[64] = {
     0,  0,  0,  0,  0,  0,  0,  0,
     5, 10, 10, 10, 10, 10, 10,  5,
    -5,  0,  0,  0,  0,  0,  0, -5,
    -5,  0,  0,  0,  0,  0,  0, -5,
    -5,  0,  0,  0,  0,  0,  0, -5,
    -5,  0,  0,  0,  0,  0,  0, -5,
    -5,  0,  0,  0,  0,  0,  0, -5,
     0,  0,  0,  5,  5,  0,  0,  0 };
static const int8_t PST_Q[64] = {
   -20,-10,-10, -5, -5,-10,-10,-20,
   -10,  0,  0,  0,  0,  0,  0,-10,
   -10,  0,  5,  5,  5,  5,  0,-10,
    -5,  0,  5,  5,  5,  5,  0, -5,
     0,  0,  5,  5,  5,  5,  0, -5,
   -10,  5,  5,  5,  5,  5,  0,-10,
   -10,  0,  5,  0,  0,  0,  0,-10,
   -20,-10,-10, -5, -5,-10,-10,-20 };
static const int8_t PST_K_MID[64] = {
   -30,-40,-40,-50,-50,-40,-40,-30,
   -30,-40,-40,-50,-50,-40,-40,-30,
   -30,-40,-40,-50,-50,-40,-40,-30,
   -30,-40,-40,-50,-50,-40,-40,-30,
   -20,-30,-30,-40,-40,-30,-30,-20,
   -10,-20,-20,-20,-20,-20,-20,-10,
    20, 20,  0,  0,  0,  0, 20, 20,
    20, 30, 10,  0,  0, 10, 30, 20 };
static const int8_t PST_K_END[64] = {
   -50,-40,-30,-20,-20,-30,-40,-50,
   -30,-20,-10,  0,  0,-10,-20,-30,
   -30,-10, 20, 30, 30, 20,-10,-30,
   -30,-10, 30, 40, 40, 30,-10,-30,
   -30,-10, 30, 40, 40, 30,-10,-30,
   -30,-10, 20, 30, 30, 20,-10,-30,
   -30,-30,  0,  0,  0,  0,-30,-30,
   -50,-30,-30,-30,-30,-30,-30,-50 };
static const int8_t *const PST[7] = { 0, PST_P, PST_N, PST_B, PST_R, PST_Q, PST_K_MID };

/* Score from the side to move's point of view. */
static int evaluate(const chess_pos_t *p)
{
    int score = 0, non_pawn = 0;
    for (int s = 0; s < 64; s++) {
        int8_t pc = p->sq[s];
        if (pc && pc != CH_P && pc != -CH_P && pc != CH_K && pc != -CH_K)
            non_pawn += VAL[pc > 0 ? pc : -pc];
    }
    bool endgame = non_pawn <= 2600;           /* roughly: queens off or few pieces left */

    for (int s = 0; s < 64; s++) {
        int8_t pc = p->sq[s];
        if (!pc) continue;
        int kind = pc > 0 ? pc : -pc;
        int idx = pc > 0 ? s : (s ^ 56);       /* mirror the board for black */
        const int8_t *t = (kind == CH_K && endgame) ? PST_K_END : PST[kind];
        int v = VAL[kind] + t[idx];
        score += pc > 0 ? v : -v;
    }
    return score * p->side;
}

/* ---- move generation --------------------------------------------------- */
static int gen_moves(const chess_pos_t *p, move_t *list, bool captures_only)
{
    int n = 0;
    int8_t to[28];
    for (int s = 0; s < 64; s++) {
        int8_t pc = p->sq[s];
        if (!pc || (pc > 0) != (p->side > 0)) continue;
        int kind = pc > 0 ? pc : -pc;
        int k = chess_legal_targets(p, s, to);
        for (int i = 0; i < k && n < MAX_MOVES; i++) {
            int8_t victim = p->sq[to[i]];
            bool ep = (kind == CH_P && to[i] == p->ep);
            bool promo = (kind == CH_P && (to[i] < 8 || to[i] >= 56));
            if (captures_only && !victim && !ep && !promo) continue;
            int vk = victim ? (victim > 0 ? victim : -victim) : (ep ? CH_P : 0);
            list[n].from = (int8_t)s;
            list[n].to = to[i];
            /* MVV-LVA: most valuable victim, least valuable attacker first */
            list[n].order = (int16_t)((vk ? 10 * VAL[vk] - kind : 0) + (promo ? 800 : 0));
            n++;
        }
    }
    return n;
}

static void pick_next(move_t *list, int n, int i)  /* selection sort, one step */
{
    int best = i;
    for (int j = i + 1; j < n; j++) if (list[j].order > list[best].order) best = j;
    if (best != i) { move_t t = list[i]; list[i] = list[best]; list[best] = t; }
}

/* ---- search -------------------------------------------------------------- */
static uint32_t s_nodes, s_budget;
static bool     s_abort;
static uint32_t s_rng = 0x2180u;

static uint32_t rnd(void) { s_rng ^= s_rng << 13; s_rng ^= s_rng >> 17; s_rng ^= s_rng << 5; return s_rng; }

static int quiesce(const chess_pos_t *p, int alpha, int beta, int qdepth)
{
    if (++s_nodes > s_budget) { s_abort = true; return 0; }
    int stand = evaluate(p);
    if (stand >= beta) return stand;
    if (stand > alpha) alpha = stand;
    if (qdepth >= Q_MAX_DEPTH) return alpha;

    move_t list[MAX_MOVES];
    int n = gen_moves(p, list, true);
    for (int i = 0; i < n; i++) {
        pick_next(list, n, i);
        chess_pos_t c = *p;
        chess_apply(&c, list[i].from, list[i].to);
        int sc = -quiesce(&c, -beta, -alpha, qdepth + 1);
        if (s_abort) return 0;
        if (sc >= beta) return sc;
        if (sc > alpha) alpha = sc;
    }
    return alpha;
}

static int search(const chess_pos_t *p, int depth, int alpha, int beta, int ply)
{
    if (++s_nodes > s_budget) { s_abort = true; return 0; }
    bool check = chess_in_check(p);
    if (check && ply < MAX_PLY) depth++;              /* look one deeper when in check */
    if (depth <= 0) return quiesce(p, alpha, beta, 0);

    move_t list[MAX_MOVES];
    int n = gen_moves(p, list, false);
    if (n == 0) return check ? -(MATE - ply) : 0;      /* mate or stalemate */

    int best = -INF;
    for (int i = 0; i < n; i++) {
        pick_next(list, n, i);
        chess_pos_t c = *p;
        chess_apply(&c, list[i].from, list[i].to);
        int sc = -search(&c, depth - 1, -beta, -alpha, ply + 1);
        if (s_abort) return 0;
        if (sc > best) best = sc;
        if (sc > alpha) alpha = sc;
        if (alpha >= beta) break;
    }
    return best;
}

/* Per level: maximum depth, node budget, random noise added at the root. */
static const struct { int depth; uint32_t nodes; int noise; } LEVEL[AI_LEVELS] = {
    { 1,   2000, 120 },    /* easy: one ply + captures, plenty of randomness */
    { 3,  12000,  20 },    /* normal */
    { 5,  40000,   4 },    /* hard: deepest search that fits the budget */
};

static uint32_t s_last_nodes;
uint32_t chess_ai_last_nodes(void) { return s_last_nodes; }

bool chess_ai_pick(const chess_pos_t *p, chess_ai_level_t level, int *from, int *to)
{
    if (level >= AI_LEVELS) level = AI_NORMAL;
    move_t root[MAX_MOVES];
    int n = gen_moves(p, root, false);
    if (n == 0) return false;

    s_rng ^= (uint32_t)(p->last_from * 131 + p->last_to * 7 + n);
    for (int i = 0; i < n; i++) root[i].order += (int16_t)(rnd() % 16U);   /* vary equal moves */

    int best_from = root[0].from, best_to = root[0].to;
    s_nodes = 0;
    s_budget = LEVEL[level].nodes;

    /* Iterative deepening: keep the result of the last depth that finished. */
    for (int depth = 1; depth <= LEVEL[level].depth; depth++) {
        s_abort = false;
        /* Moves within 'margin' of the best are searched with an open enough
         * window to get exact scores, so the random noise only ever chooses
         * between genuinely close moves (never between a score and a bound). */
        const int margin = LEVEL[level].noise;
        int alpha = -INF, best_noisy = -INF, bi = -1;
        for (int i = 0; i < n; i++) {
            pick_next(root, n, i);
            chess_pos_t c = *p;
            chess_apply(&c, root[i].from, root[i].to);
            int floor_ = (alpha == -INF) ? -INF : alpha - margin;
            int sc = -search(&c, depth - 1, -INF, -floor_, 1);
            if (s_abort) break;
            root[i].order = (int16_t)(sc > 30000 ? 30000 : (sc < -30000 ? -30000 : sc));
            if (sc > floor_) {                          /* exact score */
                int noisy = sc;
                if (sc >= MATE - MAX_PLY)  noisy += 10000;   /* never randomise a mate away */
                else if (margin)           noisy += (int)(rnd() % (uint32_t)margin) - margin / 2;
                if (noisy > best_noisy) { best_noisy = noisy; bi = i; }
            }
            if (sc > alpha) alpha = sc;
        }
        if (s_abort && bi < 0) break;          /* nothing finished at this depth */
        if (bi >= 0) { best_from = root[bi].from; best_to = root[bi].to; }
        /* best move first next iteration (order already holds the scores) */
        if (s_abort || alpha >= MATE - MAX_PLY) break;
    }
    s_last_nodes = s_nodes;
    *from = best_from;
    *to = best_to;
    return true;
}
