#include "../game/ov002_effect_steps.h"

extern int Ov002_GetSlotSpellCounterCount(int bit, int field5);
extern int Ov002_GetSpellCounterCost(Ov002Effect *p);

int Ov002_CanActivateSpendOwnSpellCounters(Ov002Effect *effect, Ov002Effect *unusedContext) {
    int n = Ov002_GetSlotSpellCounterCount(effect->player, effect->slot);

    return n >= Ov002_GetSpellCounterCost(effect);
}
