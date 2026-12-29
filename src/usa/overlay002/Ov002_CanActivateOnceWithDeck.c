#include "../game/ov002_effect_steps.h"
#include "../game/ov002_activation.h"

int Ov002_CanActivateOnceWithDeck(Ov002Effect *effect, Ov002Effect *context) {
    unsigned int v = gOv002_Duel.players[effect->player & 1].deckCount;

    if (v == 0) {
        return 0;
    }
    return Ov002_CanActivateOncePerTurn(effect, context);
}
