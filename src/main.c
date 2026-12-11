#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "terminal.h"

int main(void)
{
    terminal_enable_raw_mode();
    struct timespec ts = {0, 10000000}; // 10 мс задержка, чтобы не нагружать процессор
    while (1)
    {
        int key = terminal_read_key();
        if (key != -1)
        {
            printf("Key pressed: code = %d, char = '%c'\n", key, (key >= 32 && key <= 126) ? key : '?');
            if (key == 'q')
            {
                break;
            }
        }
        nanosleep(&ts, NULL);
    }
    terminal_disable_raw_mode();
    printf("Exiting...\n");
    return 0;
}
