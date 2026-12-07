/* Paradox 2180 - small chess AI. Written from scratch: alpha-beta search
 * with quiescence, MVV-LVA move ordering and a material + piece-square
 * evaluation. No external engine, no LVGL dependency. */
#ifndef PARADOX_CHESS_AI_H
#define PARADOX_CHESS_AI_H

#include <stdbool.h>
#include <stdint.h>
#include "chess.h"

typedef enum { AI_EASY = 0, AI_NORMAL, AI_HARD, AI_LEVELS } chess_ai_level_t;

/* Picks a move for the side to move. Returns false if there is none
 * (mate or stalemate). Runs synchronously; time is bounded by a node budget
 * per level (a fraction of a second on the PSOC Edge CM55). */
bool chess_ai_pick(const chess_pos_t *p, chess_ai_level_t level, int *from, int *to);

/* Nodes searched by the last call (for tuning). */
uint32_t chess_ai_last_nodes(void);

#endif
