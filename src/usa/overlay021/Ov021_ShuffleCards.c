#include "../game/ov021_core.h"

/* Lays each of the five cards on two of the ten places. */
int Ov021_ShuffleCards(PairGame *game) {
    int i;
    int j;
    int again;
    int count;

    for (i = 0; i < TILES; i++) {
        do {
            again = 0;
            game->tiles[i] = Ov021_GetRandom(game) % PAIRS;
            count = 0;
            for (j = 0; j < i; j++) {
                if (game->tiles[j] == game->tiles[i]) {
                    count++;
                }
            }
            if (count >= 2) {
                again = 1;
            }
        } while (again);
    }
    return 1;
}
