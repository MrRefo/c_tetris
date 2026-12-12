#include <stdio.h>
#include "render.h"
#include "piece.h"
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
            if (fx >= 0 && fx < FIELD_WIDTH && fy >= 0 && fy < FIELD_HEIGHT)
                grid[fy][fx] = p->type + 1;
        }
    }
}
void render_draw(game_t *g)
{
    int grid[FIELD_HEIGHT][FIELD_WIDTH];
    int x, y;
    build_display_grid(g, grid);
    printf("\x1b[H\x1b[2J");
    printf("Score: %ld\r\n", g->score);
    printf("+");
    for (x = 0; x < FIELD_WIDTH; x++) printf("--");
    printf("+\r\n");
    for (y = 0; y < FIELD_HEIGHT; y++) {
        printf("|");
        for (x = 0; x < FIELD_WIDTH; x++)
             printf(grid[y][x] ? "[]" : " ");
        printf("|\r\n");
    }
    printf("+");
    for (x = 0; x < FIELD_WIDTH; x++) printf("--");
    printf("+\r\n");
    if (g->game_over)
        printf("GAME OVER\r\n");
    printf("a/d - move, w - rotate, s - soft drop, space - hard drop, q - quit\r\n");
    fflush(stdout);
}