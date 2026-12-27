#include "../game/ov002_effect_steps.h"

extern int Ov002_GetSpellCounterCost(Ov002Effect *);
extern void func_ov002_021d90f0(unsigned int bit, unsigned int fld, int negn);

int Ov002_StartSpendOwnSpellCounters(Ov002Effect *effect) {
    int n = Ov002_GetSpellCounterCost(effect);

    func_ov002_021d90f0(effect->player, effect->slot, -n);
    return 1;
}
