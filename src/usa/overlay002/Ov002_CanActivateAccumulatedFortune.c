#include "../game/ov002_chain.h"

extern int Ov002_CanActivateWithDistinctChainIds(Ov002Effect *effect, Ov002Effect *previous);

/* Only as chain link 4 or higher, with no card ID twice among the links already in the chain and two
 * cards in the deck. */
int Ov002_CanActivateAccumulatedFortune(Ov002Effect *effect, Ov002Effect *previous) {
    if (EFFECTS.current + 1 < 4) {
        return 0;
    }
    if (Ov002_CanActivateWithDistinctChainIds(effect, previous)) {
        return DUEL.players[effect->player & 1].deckCount >= 2;
    }
    return 0;
}
