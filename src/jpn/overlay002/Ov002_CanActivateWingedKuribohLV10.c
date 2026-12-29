#include "../game/ov002_chain.h"
#include "../game/ov002_turn.h"
#include "../game/ov002_summon_rules.h"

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
