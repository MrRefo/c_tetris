#include <stdlib.h>
#include "game.h"
#include "field.h"
#include "piece.h"
#include "tetris.h"


static void spawn_random_piece(game_t *g) {
    int type = rand() % PIECE_TYPES;
    piece_spawn(&g->current, type);
}

void game_init(game_t *g) {
    field_init(g);
    g->score = 0;
    g->game_over = 0;
    spawn_random_piece(g);
}

int field_check_collision(game_t *g, piece_t *p) {
    int px, py;
    for (py = 0; py < PIECE_SIZE; py++) {
        for (px = 0; px < PIECE_SIZE; px++) {
            if (!piece_get_cell(p->type, p->rotation, px, py))
                continue;
            int fx = p->x + px;
            int fy = p->y + py;
            if (fx < 0 || fx >= FIELD_WIDTH || fy >= FIELD_HEIGHT)
                 return 1;
            if (fy >= 0 && g->cells[fy][fx] != 0)
                return 1;
        }
    }
    return 0;
}

int game_try_move(game_t *g, int dx, int dy, int drotation) {
    piece_t backup = g->current;
    g->current.x += dx;
    g->current.y += dy;
    g->current.rotation = (g->current.rotation + drotation + PIECE_ROTATIONS)
    % PIECE_ROTATIONS;
    if (field_check_collision(g, &g->current)) {
        g->current = backup;
        return 0;
    }
    return 1;
}
