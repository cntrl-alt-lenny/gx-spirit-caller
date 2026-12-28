#include "../game/ov002_effect_steps.h"

extern int Ov002_GetDiscardCostCount(Ov002Effect *effect);
extern void Ov002_RequestDiscardAsCost(int player, int count, int monstersOnly, int spellsOnly);

int Ov002_StartDiscardCost(Ov002Effect *effect, Ov002Effect *unusedPrevious) {
    if (effect->event != EVENT_USE_SPELL_TRAP_TABLE) {
        int count = Ov002_GetDiscardCostCount(effect);
        if (count > 0) {
            Ov002_RequestDiscardAsCost(effect->player, count, 0, 0);
        }
    }
    return 1;
}
