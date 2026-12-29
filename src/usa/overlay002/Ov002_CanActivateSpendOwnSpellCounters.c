#include "../game/ov002_effect.h"
#include "../game/ov002_activation.h"
#include "../game/ov002_costs.h"
#include "../game/ov002_counters.h"

int Ov002_CanActivateSpendOwnSpellCounters(Ov002Effect *effect, Ov002Effect *previous) {
    int counters = Ov002_GetSlotSpellCounterCount(effect->player, effect->slot);

    return counters >= Ov002_GetSpellCounterCost(effect);
}
