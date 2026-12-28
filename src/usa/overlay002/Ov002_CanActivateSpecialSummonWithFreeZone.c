#include "../game/ov002_effect_steps.h"

extern int Ov002_CountFreeMonsterZonesFor(const void *unusedEffect, int player);
extern int Ov002_CanSpecialSummon(int player);

int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect, Ov002Effect *unusedContext) {
    int player = effect->player ^ effect->swapPlayer;

    if (Ov002_CountFreeMonsterZonesFor(effect, player) == 0) {
        return 0;
    }
    return Ov002_CanSpecialSummon(player) != 0;
}
