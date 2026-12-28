#include "../game/ov002_effect_steps.h"

extern int Ov002_CanActivateSpecialSummonFromList(Ov002Effect *effect, Ov002Effect *unusedContext);
extern int Ov002_CanActivateWithDiscardCost(Ov002Effect *effect, Ov002Effect *unusedContext);

int Ov002_CanActivateSummonFromListWithDiscard(Ov002Effect *effect, Ov002Effect *context) {
    if (Ov002_CanActivateSpecialSummonFromList(effect, context) == 0) {
        return 0;
    }
    return Ov002_CanActivateWithDiscardCost(effect, context) != 0;
}
