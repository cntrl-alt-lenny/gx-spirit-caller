#include "../game/ov002_effect_steps.h"
#include "../game/ov002_costs.h"
#include "../game/ov002_queue.h"

int Ov002_StartSpendOwnSpellCounters(Ov002Effect *effect) {
    int n = Ov002_GetSpellCounterCost(effect);

    Ov002_QueueChangeCappedCounters(effect->player, effect->slot, -n);
    return 1;
}
