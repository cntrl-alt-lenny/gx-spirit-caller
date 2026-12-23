#include "../game/ov021_core.h"

/* Closes the script and hides the texts. The original does not free the list of cards. */
int Ov021_EndPairGame(PairGame *game) {
    if (game->script != 0) {
        func_02021278(game->script);
        game->script = 0;
    }
    Ov021_ShowPairGame(game, 0);
    return 1;
}
