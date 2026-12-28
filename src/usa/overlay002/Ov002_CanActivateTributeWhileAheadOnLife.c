#include "../game/ov002_chain.h"

extern int Ov002_CanTribute(int tributingPlayer, int player, int slot);

/* Only in the first main phase, if this card can be tributed and its player has more life points. */
int Ov002_CanActivateTributeWhileAheadOnLife(Ov002Effect *effect) {
    if (DUEL.phase != MAIN_PHASE_1) {
        return 0;
    }
    if (Ov002_CanTribute(effect->player, effect->player, effect->slot) == 0) {
        return 0;
    }
    return DUEL.players[effect->player & 1].lifePoints >
            DUEL.players[(1 - effect->player) & 1].lifePoints;
}
