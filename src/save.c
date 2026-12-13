#include <stdio.h>
#include "save.h"
#include "tetris.h"

void save_score(game_t *g) {
    FILE *f;
    fopen_s(&f, "score", "w");
    if (!f) return;
    fprintf(f, "%ld", g->score);
    fclose(f);
}

int load_score() {
    FILE *f;
    f = fopen("score", "r");
    if (!f) return 0;
    long sc;
    if (fscanf(f, "%ld", &sc) != 1) {
        return 0;
    }
    fclose(f);
    return sc;
}