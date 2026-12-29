#include "../game/ov002_turn.h"
#include "../game/ov002_effect.h"
#include "../game/ov002_list_actions.h"

int Ov002_ResolveAncientTelescope(Ov002Effect *effect) {
    unsigned player = effect->player;

    if ((int)gOv002_Duel.players[(1 - player) & 1].deckCount != 0 &&
            PLAYER_TYPE[player] == 0) {
        Ov002_OpenCardList(player, 5, effect->id, 0);
    }
    return 0;
}
