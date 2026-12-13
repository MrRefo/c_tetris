#include <stdlib.h>
#include "game.h"
#include "field.h"
#include "piece.h"
#include "tetris.h"

static void compute_ghost_y(game_t *g) {
    int initial_y = g->current.y;
    while (!field_check_collision(g, &g->current)) {
        g->current.y += 1;
    }
    g->ghost_y = g->current.y - 1;
    g->current.y = initial_y;
}

static void spawn_random_piece(game_t *g) {
    int type = rand() % PIECE_TYPES;
    g->current = g->next;
    piece_spawn(&g->next, type);
}

void game_init(game_t *g) {
    field_init(g);
    g->score = 0;
    g->game_over = 0;
    g->can_hold = 1;
    spawn_random_piece(g);
    spawn_random_piece(g);
    g->hold.type = -1; // type = -1 значит, что hold пустой
    compute_ghost_y(g);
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
    compute_ghost_y(g);
    return 1;
}

void game_try_hold(game_t *g) {
    if (g->can_hold) {
        // piece_spawn чтобы сбросить состояние перед сохранением
        piece_spawn(&g->current, g->current.type);
        piece_t temp = g->current;
        if (g->hold.type == -1) {  // -1 если hold пустой
            spawn_random_piece(g);
        }
        else {
            g->current = g->hold;
        }
        g->hold = temp;
        g->can_hold = 0;
    }
    compute_ghost_y(g);
}


void field_lock_piece(game_t *g)
{
    piece_t *p = &g->current;
    int px, py;
    for (py = 0; py < PIECE_SIZE; py++) {
        for (px = 0; px < PIECE_SIZE; px++) {
            if (!piece_get_cell(p->type, p->rotation, px, py))
                continue;
            int fx = p->x + px;
            int fy = p->y + py;
            if (fy >= 0 && fy < FIELD_HEIGHT && fx >= 0 && fx < FIELD_WIDTH)
                g->cells[fy][fx] = p->type + 1;
        }
    }
    g->can_hold = 1;
}
static int row_is_full(game_t *g, int row)
{
    int x;
    for (x = 0; x < FIELD_WIDTH; x++)
        if (g->cells[row][x] == 0)
            return 0;
    return 1;
}
static void remove_row(game_t *g, int row)
{
    int y, x;
    for (y = row; y > 0; y--)
        for (x = 0; x < FIELD_WIDTH; x++)
            g->cells[y][x] = g->cells[y - 1][x];
    for (x = 0; x < FIELD_WIDTH; x++)
        g->cells[0][x] = 0;
}
int field_clear_lines(game_t *g)
{
    int y = FIELD_HEIGHT - 1;
    int cleared = 0;
    while (y >= 0) {
        if (row_is_full(g, y)) {
            remove_row(g, y);
             cleared++;
            /* строка сверху сместилась на место текущей - проверяем её же снова */
        } else {
            y--;
        }
    }
    return cleared;
}

static void lock_and_spawn_next(game_t *g)
{
    int lines;
    field_lock_piece(g);
    lines = field_clear_lines(g);
    if (lines > 0)
        g->score += lines * 100;
    spawn_random_piece(g);
    if (field_check_collision(g, &g->current))
        g->game_over = 1;
    compute_ghost_y(g);
}

void game_tick(game_t *g) {
    if (g->game_over) return;
    if (!game_try_move(g, 0, 1, 0)) {
        lock_and_spawn_next(g);
    }
}

void game_hard_drop(game_t *g)
{
    if (g->game_over)
        return;
    while (game_try_move(g, 0, 1, 0))
        ;
    lock_and_spawn_next(g);
}