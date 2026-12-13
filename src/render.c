#include <stdio.h>
#include "render.h"
#include "piece.h"

// 0 - пусто, >0 - тип фигуры, -1 - проекция
static void build_display_grid(game_t *g, int grid[FIELD_HEIGHT][FIELD_WIDTH])
{
    int x, y;
    for (y = 0; y < FIELD_HEIGHT; y++)
        for (x = 0; x < FIELD_WIDTH; x++)
            grid[y][x] = g->cells[y][x];
    piece_t *p = &g->current;
    for (y = 0; y < PIECE_SIZE; y++) {
        for (x = 0; x < PIECE_SIZE; x++) {
            if (!piece_get_cell(p->type, p->rotation, x, y))
                continue;
            int fx = p->x + x;
            int fy = p->y + y;
            int gy = g->ghost_y + y;
            if (fx >= 0 && fx < FIELD_WIDTH && gy >= 0 && gy < FIELD_HEIGHT)
                grid[gy][fx] = -1;
            if (fx >= 0 && fx < FIELD_WIDTH && fy >= 0 && fy < FIELD_HEIGHT)
                grid[fy][fx] = p->type + 1;
        }
    }
}

static void draw_next_and_hold(game_t *g, int y) {
    // защита от сломанной отрисовки, если сбоку не хватает места, чтобы отрисовать следующую и удержанную фигуры
    if (PIECE_SIZE * 2 + 2 <= FIELD_HEIGHT) {
        if (y == 0) {
            printf("    Next:");
        }
        else if (1 <= y && y < PIECE_SIZE + 1) {
            printf("    ");
            for (int x = 0; x < PIECE_SIZE; x++) {
                printf(piece_get_cell(g->next.type, g->next.rotation, x, y-1) ? "[]" : "  ");
            }
        }
        else if (y == PIECE_SIZE + 1) {
            printf("    Hold:");
        }
        else if (g->hold.type != -1 && PIECE_SIZE + 2 <= y && y < PIECE_SIZE * 2 + 2) {
            printf("    ");
            for (int x = 0; x < PIECE_SIZE; x++) {
                printf(piece_get_cell(g->hold.type, g->hold.rotation, x, y-PIECE_SIZE-2) ? "[]" : "  ");
            }
        }
    }
}

void render_draw(game_t *g)
{
    int grid[FIELD_HEIGHT][FIELD_WIDTH];
    int x, y;
    build_display_grid(g, grid);
    printf("\x1b[H\x1b[2J");
    printf("Score: %ld     Highscore: %ld\r\n", g->score, g->high_score);
    printf("+");
    for (x = 0; x < FIELD_WIDTH; x++) printf("--");
    printf("+\r\n");
    for (y = 0; y < FIELD_HEIGHT; y++) {
        printf("|");
        for (x = 0; x < FIELD_WIDTH; x++) {
            if (grid[y][x] == 0) {
                printf("  ");
            }
            else if (grid[y][x] == -1) {
                printf("::");
            }
            else {
                printf("[]");
            }
        }
        printf("|");
        draw_next_and_hold(g, y);
        printf("\r\n");
    }
    printf("+");
    for (x = 0; x < FIELD_WIDTH; x++) printf("--");
    printf("+\r\n");
    if (g->game_over)
        printf("GAME OVER\r\n");
    printf("a/d - move, w - rotate, s - soft drop, space - hard drop, q - quit, e - hold\r\n");
    fflush(stdout);
}