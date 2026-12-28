#include "../game/ov002_effect.h"

extern int Ov002_GetSlotSpellCounterCount(int player, int slot);
extern int Ov002_GetSpellCounterCost(Ov002Effect *p);

int Ov002_CanActivateSpendOwnSpellCounters(Ov002Effect *effect, Ov002Effect *previous) {
    int counters = Ov002_GetSlotSpellCounterCount(effect->player, effect->slot);

    return counters >= Ov002_GetSpellCounterCost(effect);
}
