#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "terminal.h"
#include "tetris.h"
#include "game.h"

int main(void) {
    terminal_enable_raw_mode();
    struct timespec ts = {0, 10000000};
    game_t game;
    game_init(&game);

    while (1) {
        int key = terminal_read_key();
        if (key != -1) {
            if (key == 'q') {
                break;
            }
            else if (key == 'a') {
                game_try_move(&game, -1, 0, 0);
                printf("x: %d, y: %d", game.current.x, game.current.y);
            }
            else if (key == 'd') {
                game_try_move(&game, 1, 0, 0);
                printf("x: %d, y: %d", game.current.x, game.current.y);
            }
        }
        nanosleep(&ts, NULL);
    }
    terminal_disable_raw_mode();
    printf("Exiting...\n");
    return 0;
}
