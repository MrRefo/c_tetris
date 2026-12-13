#include <stdlib.h>
#include <time.h>
#include "tetris.h"
#include "terminal.h"
#include "game.h"
#include "render.h"
#include "save.h"
#define TICK_MS 16
#define BASE_INTERVAL 500
#define MIN_INTERVAL 100
#define SCORE_TO_NEW_LEVEL 500
#define LEVEL_ACCELERATION 50

static long timespec_diff_ms(struct timespec *a, struct timespec *b)
{
    long sec_diff = a->tv_sec - b->tv_sec;
    long nsec_diff = a->tv_nsec - b->tv_nsec;
    return sec_diff * 1000 + nsec_diff / 1000000;
}
static void handle_key(game_t *g, int key)
{
    switch (key) {
        case 'a': game_try_move(g, -1, 0, 0); break;
        case 'd': game_try_move(g, 1, 0, 0); break;
        case 's': game_try_move(g, 0, 1, 0); break;
        case 'w': game_try_move(g, 0, 0, 1); break;
        case 'e': game_try_hold(g); break;
        case ' ': game_hard_drop(g); break;
        default: break;
    }
}
int main(void)
{
    game_t g;
    struct timespec now, last_tick;
    int running = 1;
    srand((unsigned int)time(NULL));
    terminal_enable_raw_mode();
    game_init(&g);
    g.high_score = load_score();
    clock_gettime(CLOCK_MONOTONIC, &last_tick);
    int drop_interval = BASE_INTERVAL;

    while (running) {
        int key = terminal_read_key();
        if (key == 'q')
            running = 0;
        else if (key != -1 && !g.game_over)
            handle_key(&g, key);
        clock_gettime(CLOCK_MONOTONIC, &now);
        if (!g.game_over && timespec_diff_ms(&now, &last_tick) >= drop_interval) {
            game_tick(&g);
            last_tick = now;
            long level = g.score / SCORE_TO_NEW_LEVEL;
            drop_interval = BASE_INTERVAL - level * LEVEL_ACCELERATION;
            if (drop_interval < MIN_INTERVAL) {
                drop_interval = MIN_INTERVAL;
            }
        }
        render_draw(&g);
        struct timespec sleep_time = { 0, TICK_MS * 1000000L };
        nanosleep(&sleep_time, NULL);
    }
    if  (g.high_score < g.score) {
        save_score(&g);
    }
    terminal_disable_raw_mode();
    return 0;
}