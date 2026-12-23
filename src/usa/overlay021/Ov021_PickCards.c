#include "../game/ov021_core.h"

/* Picks five different cards from the list. */
int Ov021_PickCards(PairGame *game) {
    int i;
    int j;
    int again;

    for (i = 0; i < PAIRS; i++) {
        do {
            again = 0;
            game->cards[i] = game->cardList[Ov021_GetRandom(game) % game->cardListCount];
            for (j = 0; j < i; j++) {
                if (game->cards[j] == game->cards[i]) {
                    again = 1;
                    break;
                }
            }
        } while (again);
    }
    return 1;
}
