#include "../game/ov002_effect.h"
#include "../game/ov002_activation_summon.h"
#include "../game/ov002_counters.h"

int Ov002_CanActivateSelfTributeWithTwoCounters(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_GetSlotCounterBelowLimit(effect->player, effect->slot) < 2) {
        return 0;
    }
    return Ov002_CanActivateTributeSelfToSpecialSummon(effect, previous);
}
