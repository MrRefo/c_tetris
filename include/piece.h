#ifndef C_TETRIS_PIECE_H
#define C_TETRIS_PIECE_H
#include "tetris.h"

int piece_get_cell(int type, int rotation, int px, int py);
void piece_spawn(piece_t *p, int type);

#endif //C_TETRIS_PIECE_H
