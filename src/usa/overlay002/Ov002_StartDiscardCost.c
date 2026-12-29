#include "../game/ov002_effect_steps.h"
#include "../game/ov002_costs.h"
#include "../game/ov002_request.h"
#include "../game/ov002_start_effect.h"

int Ov002_StartDiscardCost(Ov002Effect *effect, Ov002Effect *unusedPrevious) {
    if (effect->event != EVENT_USE_SPELL_TRAP_TABLE) {
        int count = Ov002_GetDiscardCostCount(effect);
        if (count > 0) {
            Ov002_RequestDiscardAsCost(effect->player, count, 0, 0);
        }
    }
    return 1;
}
