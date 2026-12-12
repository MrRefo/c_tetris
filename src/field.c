#include <string.h>
#include "field.h"

void field_init(game_t *game) {
    memset(game->cells, 0, sizeof(game->cells));
}