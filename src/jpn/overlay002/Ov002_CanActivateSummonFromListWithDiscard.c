#include "../game/ov002_effect_steps.h"
#include "../game/ov002_activation.h"
#include "../game/ov002_activation_summon.h"

int Ov002_CanActivateSummonFromListWithDiscard(Ov002Effect *effect, Ov002Effect *context) {
    if (Ov002_CanActivateSpecialSummonFromList(effect, context) == 0) {
        return 0;
    }
    return Ov002_CanActivateWithDiscardCost(effect, context) != 0;
}
