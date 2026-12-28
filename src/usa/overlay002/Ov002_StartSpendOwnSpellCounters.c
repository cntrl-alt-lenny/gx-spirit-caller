#include "../game/ov002_effect_steps.h"

extern int Ov002_GetSpellCounterCost(Ov002Effect *p);
extern void Ov002_QueueChangeCappedCounters(int bit, int fld, int negn);

int Ov002_StartSpendOwnSpellCounters(Ov002Effect *effect) {
    int n = Ov002_GetSpellCounterCost(effect);

    Ov002_QueueChangeCappedCounters(effect->player, effect->slot, -n);
    return 1;
}
