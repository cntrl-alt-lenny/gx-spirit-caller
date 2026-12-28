#include "../game/ov002_effect_steps.h"

extern int func_ov002_021b9d20(int bit, int field5);
extern int Ov002_GetSpellCounterCost(Ov002Effect *);

int Ov002_CanActivateSpendOwnSpellCounters(Ov002Effect *effect, Ov002Effect *unusedContext) {
    int n = func_ov002_021b9d20(effect->player, effect->slot);

    return n >= Ov002_GetSpellCounterCost(effect);
}
