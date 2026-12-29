#include "../game/ov002_effect_steps.h"
#include "../game/ov002_activation.h"
#include "../game/ov002_costs.h"

/* The same event skips payment in Ov002_StartDiscardCost. */
int Ov002_CanActivateWithDiscardCost(Ov002Effect *effect, Ov002Effect *unusedContext) {
    if (effect->event != EVENT_USE_SPELL_TRAP_TABLE) {
        int count = Ov002_GetDiscardCostCount(effect);
        if (Ov002_HasDiscardCostCards(effect->player, count, effect->copy, 0, 0) == 0) {
            return 0;
        }
    }
    return 1;
}
