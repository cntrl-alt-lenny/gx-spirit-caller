#include "../game/ov002_effect.h"

extern int Ov002_GetSlotCounterBelowLimit(int player, int slot);
extern int Ov002_CanActivateTributeSelfToSpecialSummon(Ov002Effect *effect,
        Ov002Effect *unusedContext);

int Ov002_CanActivateSelfTributeWithTwoCounters(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_GetSlotCounterBelowLimit(effect->player, effect->slot) < 2) {
        return 0;
    }
    return Ov002_CanActivateTributeSelfToSpecialSummon(effect, previous);
}
