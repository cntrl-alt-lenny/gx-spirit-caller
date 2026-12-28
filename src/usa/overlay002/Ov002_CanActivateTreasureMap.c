#include "../game/ov002_chain.h"

extern int Ov002_MatchesTreasureMapResponse(Ov002Effect *previous, int copy);

/* The slot of the effect has a serial other than 0, and Treasure Map can respond to the effect
 * before it. */
int Ov002_CanActivateTreasureMap(Ov002Effect *effect, Ov002Effect *previous) {
    if (previous == 0) {
        return 0;
    }
    if (DUEL.players[effect->player & 1].slots[effect->slot].serial == 0) {
        return 0;
    }
    return Ov002_MatchesTreasureMapResponse(previous, effect->copy);
}
