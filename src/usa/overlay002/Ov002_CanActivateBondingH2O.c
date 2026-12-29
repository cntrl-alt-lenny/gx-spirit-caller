#include "../game/ov002_effect_steps.h"
#include "../game/ov002_activation_summon.h"
#include "../game/ov002_field_counts.h"

int Ov002_CanActivateBondingH2O(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_CanActivateSummonFromDeckOrList(effect, previous) == 0) {
        return 0;
    }
    if (effect->event != EVENT_USE_SPELL_TRAP_TABLE) {
        effect->targets[2] = 0;
        if (Ov002_CountFittingSlots(effect) < 2) {
            return 0;
        }
        effect->targets[2] = 2;
        if (Ov002_CountFittingSlots(effect) == 0) {
            return 0;
        }
    } else {
        if (Ov002_CountFreeMonsterZonesFor(effect, effect->player) == 0) {
            return 0;
        }
    }
    return 2;
}
