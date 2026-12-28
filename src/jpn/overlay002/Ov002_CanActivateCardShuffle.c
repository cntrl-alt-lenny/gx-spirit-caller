#include "../game/ov002_effect_steps.h"

extern int Ov002_CanActivateOncePerTurn(Ov002Effect *effect, Ov002Effect *unusedContext);

/* Once per turn, when either player has a card in the deck. */
int Ov002_CanActivateCardShuffle(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_CanActivateOncePerTurn(effect, previous) == 0) {
        return 0;
    }
    if (DUEL.players[effect->player & 1].deckCount != 0) {
        return 1;
    }
    return DUEL.players[(1 - effect->player) & 1].deckCount != 0;
}
