#include "../game/ov002_effect_steps.h"
#include "../game/ov002_activation.h"
#include "../game/ov002_costs.h"

int Ov002_CanActivateDrawWithHandCost(Ov002Effect *effect, Ov002Effect *context) {
    int p = Ov002_GetEffectDrawCount(effect);
    unsigned int v = gOv002_Duel.players[effect->player & 1].deckCount;

    if (v < (unsigned int)p) {
        return 0;
    }
    return Ov002_CanActivateWithListableOtherHandCard(effect, context);
}
