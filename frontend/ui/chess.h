/* Paradox 2180 - chess rules (legal moves only). Written from scratch. The AI is in chess_ai.c. */
#ifndef PARADOX_CHESS_H
#define PARADOX_CHESS_H

#include <stdbool.h>
#include <stdint.h>

/* pieces: positive = white, negative = black */
enum { CH_EMPTY = 0, CH_P = 1, CH_N, CH_B, CH_R, CH_Q, CH_K };

/* square index: 0 = a8 (top-left from white's view), 63 = h1 */
typedef struct {
    int8_t sq[64];
    int8_t side;        /* +1 white to move, -1 black */
    uint8_t castle;     /* bit0 white K-side, bit1 white Q-side, bit2 black K, bit3 black Q */
    int8_t ep;          /* en-passant target square or -1 */
    int8_t last_from, last_to;
} chess_pos_t;

typedef enum { CH_PLAYING = 0, CH_CHECK, CH_MATE, CH_STALEMATE } chess_status_t;

void chess_reset(chess_pos_t *p);
/* fills 'to' with the legal destinations of the piece on 'from'; returns the count */
int chess_legal_targets(const chess_pos_t *p, int from, int8_t to[28]);
/* plays a move if it is legal (pawns promote to a queen); returns true on success */
bool chess_move(chess_pos_t *p, int from, int to);
chess_status_t chess_status(const chess_pos_t *p);
int chess_king_square(const chess_pos_t *p, int8_t side);
/* plays a move already known to be legal (no checks) - used by the AI search */
void chess_apply(chess_pos_t *p, int from, int to);
/* true if the side to move is in check */
bool chess_in_check(const chess_pos_t *p);

#endif
