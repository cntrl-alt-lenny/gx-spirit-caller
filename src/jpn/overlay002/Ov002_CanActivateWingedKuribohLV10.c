#include "../game/ov002_chain.h"
#include "../game/ov002_turn.h"

extern int Ov002_CanTribute(int tributingPlayer, int player, int slot);

/* In the Battle Phase of the other player's turn, if the card can be tributed. */
int Ov002_CanActivateWingedKuribohLV10(Ov002Effect *effect) {
    if (TURN.turnPlayer == effect->player) {
        return 0;
    }
    if (TURN.phase != BATTLE_PHASE) {
        return 0;
    }
    return Ov002_CanTribute(effect->player, effect->player, effect->slot);
}
