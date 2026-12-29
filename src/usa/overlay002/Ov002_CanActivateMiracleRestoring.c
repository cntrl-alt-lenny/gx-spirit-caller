#include "../game/ov002_effect.h"
#include "../game/ov002_activation_summon.h"
#include "../game/ov002_costs.h"
#include "../game/ov002_counters.h"

int Ov002_CanActivateMiracleRestoring(Ov002Effect *effect, Ov002Effect *previous) {
    int counters = Ov002_CountSpellCountersOf(effect->player);

    if (counters < Ov002_GetSpellCounterCost(effect)) {
        return 0;
    }
    return Ov002_CanActivateSpecialSummonFromList(effect, previous);
}
