#include "../game/ov002_effect_steps.h"

extern int Ov002_CountFreeMonsterZonesFor(const void *unusedEffect, int player);
extern int Ov002_CanSpecialSummon(int player);

int Ov002_CanActivateSpecialSummonFromList(Ov002Effect *effect, Ov002Effect *unusedContext) {
    int player;
    int filter;

    player = effect->player ^ effect->swapPlayer;
    if (Ov002_CountFreeMonsterZonesFor(effect, player) == 0) {
        return 0;
    }
    if (Ov002_CanSpecialSummon(player) == 0) {
        return 0;
    }
    filter = Ov002_GetCardListArgument(effect);
    return Ov002_CountListableCards(player, effect->id, filter) != 0;
}
