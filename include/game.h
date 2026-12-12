#ifndef C_TETRIS_GAME_H
#define C_TETRIS_GAME_H
#include "tetris.h"

void game_init(game_t *g);
int field_check_collision(game_t *g, piece_t *p);
int game_try_move(game_t *g, int dx, int dy, int drotation);

#endif //C_TETRIS_GAME_H
