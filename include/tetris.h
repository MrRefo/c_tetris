#ifndef FIRST_TETRIS_H
#define FIRST_TETRIS_H

#define FIELD_WIDTH 10
#define FIELD_HEIGHT 20

#define PIECE_TYPES 7

#define PIECE_SIZE 4 /* фигура вписана в сетку 4x4 */
#define PIECE_ROTATIONS 4

typedef struct {
    int type;       /* 0..6 - тип фигуры (I, O, T, S, Z, J, L) */
    int rotation;   /* 0..3 - текущий поворот */
    int x, y;       /* позиция левого верхнего угла сетки 4x4 на поле */
} piece_t;

typedef struct {
    long score;
    long high_score;
    int cells[FIELD_HEIGHT][FIELD_WIDTH]; /* 0 - пусто, >0 - тип фигуры + 1 */
    piece_t current;
    piece_t next;
    piece_t hold;
    int game_over;
    int can_hold;
    int ghost_y;
} game_t;

#endif
