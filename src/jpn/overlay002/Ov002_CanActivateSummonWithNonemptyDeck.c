#include "../game/ov002_effect_steps.h"
#include "../game/ov002_activation_summon.h"

int Ov002_CanActivateSummonWithNonemptyDeck(Ov002Effect *effect, Ov002Effect *context) {
    unsigned int deckCount = gOv002_Duel.players[effect->player & 1].deckCount;

    if (deckCount == 0) {
        return 0;
    }
    return Ov002_CanActivateSpecialSummonWithFreeZone(effect, context);
}
