#include "../game/ov002_effect_steps.h"
#include "../game/ov002_costs.h"
#include "../game/ov002_field_counts.h"

int Ov002_CanActivateDarknessApproaches(Ov002Effect *effect) {
    if (Ov002_CountActiveCards(LIGHT_OF_INTERVENTION) != 0) {
        return 0;
    }
    if (effect->event != EVENT_USE_SPELL_TRAP_TABLE) {
        if (Ov002_HasDiscardCostCards(effect->player, 2, effect->copy, 0, 0) == 0) {
            return 0;
        }
    }
    return 1;
}
