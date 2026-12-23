#include "../game/ov021_core.h"

enum { PAIR_GAME_WAIT, PAIR_GAME_CHOOSE, PAIR_GAME_COMPARE, PAIR_GAME_OVER };

/* Waits three frames and deals, then goes back and forth between a choice and its result. Nothing
 * sets the last state. */
int Ov021_UpdatePairGame(PairGame *game) {
    switch (game->state) {
    case PAIR_GAME_WAIT:
        if (game->timer == 3) {
            Ov021_DealCards(game);
            game->state = PAIR_GAME_CHOOSE;
            game->timer = 0;
        }
        break;
    case PAIR_GAME_CHOOSE:
        Ov021_ChooseCard(game);
        if (game->stateDone != 0) {
            game->stateDone = 0;
            game->state = PAIR_GAME_COMPARE;
            game->timer = 0;
        }
        break;
    case PAIR_GAME_COMPARE:
        Ov021_CompareCards(game);
        if (game->stateDone != 0) {
            game->stateDone = 0;
            game->state = PAIR_GAME_CHOOSE;
            game->timer = 0;
        }
        break;
    case PAIR_GAME_OVER:
        return 0;
    }
    game->timer += 1;
    return 1;
}
