#include "../game/ov002_effect_steps.h"

extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_GetSlotSpellCounterCount(int arg0, int arg1);
extern int Ov002_GetSpellCounterCost(Ov002Effect *p);
extern int Ov002_CanTribute(int tributingPlayer, int player, int slot);
extern int Ov002_CountFreeMonsterZonesFor(const void *unusedEffect, int player);
extern int Ov002_IsZoneUsable(int player, int slot);

int Ov002_CanActivateSpendCountersAndTribute(Ov002Effect *effect) {
    int actingPlayer = effect->player ^ effect->swapPlayer;
    int n;

    if (Ov002_CanSpecialSummon(actingPlayer) == 0) {
        return 0;
    }
    n = Ov002_GetSlotSpellCounterCount(effect->player, effect->slot);
    if (n < Ov002_GetSpellCounterCost(effect)) {
        return 0;
    }
    if (Ov002_CanTribute(actingPlayer, effect->player, effect->slot) == 0) {
        return 0;
    }
    if (Ov002_CountFreeMonsterZonesFor(effect, actingPlayer) != 0 ||
            (actingPlayer == effect->player &&
            Ov002_IsZoneUsable(effect->player, effect->slot) != 0)) {
        return 1;
    }
    return 0;
}
