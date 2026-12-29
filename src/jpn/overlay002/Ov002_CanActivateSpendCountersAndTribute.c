#include "../game/ov002_effect.h"
#include "../game/ov002_costs.h"
#include "../game/ov002_counters.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_slot_stats.h"
#include "../game/ov002_summon_rules.h"

int Ov002_CanActivateSpendCountersAndTribute(Ov002Effect *effect) {
    int actingPlayer = effect->player ^ effect->swapPlayer;
    int counters;

    if (Ov002_CanSpecialSummon(actingPlayer) == 0) {
        return 0;
    }
    counters = Ov002_GetSlotSpellCounterCount(effect->player, effect->slot);
    if (counters < Ov002_GetSpellCounterCost(effect)) {
        return 0;
    }
    if (Ov002_CanTribute(actingPlayer, effect->player, effect->slot) == 0) {
        return 0;
    }
    if (Ov002_CountFreeMonsterZonesFor(effect, actingPlayer) != 0 ||
            (actingPlayer == effect->player &&
            Ov002_IsZoneUsable(effect->player, effect->slot) != 0)) {
        return 1;
    }
    return 0;
}
