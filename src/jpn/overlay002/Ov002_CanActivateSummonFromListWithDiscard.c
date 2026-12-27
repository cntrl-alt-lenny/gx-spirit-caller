#include "../game/ov002_effect_steps.h"

extern int Ov002_CanActivateSpecialSummonFromList(int effect, int);
extern int Ov002_CanActivateWithDiscardCost(int effect, int);

int Ov002_CanActivateSummonFromListWithDiscard(int effect, int context) {
    if (Ov002_CanActivateSpecialSummonFromList(effect, context) == 0) {
        return 0;
    }
    return Ov002_CanActivateWithDiscardCost(effect, context) != 0;
}
