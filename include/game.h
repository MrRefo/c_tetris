#ifndef C_TETRIS_GAME_H
#define C_TETRIS_GAME_H
#include "tetris.h"

void game_init(game_t *g);
int field_check_collision(game_t *g, piece_t *p);
int game_try_move(game_t *g, int dx, int dy, int drotation);
void field_lock_piece(game_t *g);
int field_clear_lines(game_t *g);
void game_tick(game_t *g);
void game_hard_drop(game_t *g);
void game_try_hold(game_t *g);

#endif //C_TETRIS_GAME_H
