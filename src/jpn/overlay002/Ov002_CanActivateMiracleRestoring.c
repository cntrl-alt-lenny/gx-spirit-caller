#include "../game/ov002_effect.h"

extern int Ov002_CountSpellCountersOf(int player);
extern int Ov002_GetSpellCounterCost(Ov002Effect *p);
extern int Ov002_CanActivateSpecialSummonFromList(Ov002Effect *effect, Ov002Effect *unusedContext);

int Ov002_CanActivateMiracleRestoring(Ov002Effect *effect, Ov002Effect *previous) {
    int counters = Ov002_CountSpellCountersOf(effect->player);

    if (counters < Ov002_GetSpellCounterCost(effect)) {
        return 0;
    }
    return Ov002_CanActivateSpecialSummonFromList(effect, previous);
}
