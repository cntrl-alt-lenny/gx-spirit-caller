#include "../game/ov002_effect.h"
#include "game/ov002_effect_cards.h"

extern int Ov002_CanTribute(int tributingPlayer, int player, int slot);
extern int Ov002_CountFreeMonsterZonesFor(const void *unusedEffect, int player);
extern int Ov002_CanSpecialSummon(int player);
extern int Ov002_CountInGrave(int side, u32 id);

int Ov002_CanActivateValkyrionTheMagnaWarrior(Ov002Effect *effect) {
    int actingPlayer = effect->player ^ effect->swapPlayer;

    if (Ov002_CanTribute(actingPlayer, effect->player, effect->slot) == 0) {
        return 0;
    }
    if (Ov002_CountFreeMonsterZonesFor(effect, actingPlayer) <
            (actingPlayer != effect->player) + 2) {
        return 0;
    }
    if (Ov002_CanSpecialSummon(actingPlayer) == 0) {
        return 0;
    }
    if (Ov002_CountInGrave(actingPlayer, ALPHA_THE_MAGNET_WARRIOR) == 0) {
        return 0;
    }
    if (Ov002_CountInGrave(actingPlayer, BETA_THE_MAGNET_WARRIOR) == 0) {
        return 0;
    }
    if (Ov002_CountInGrave(actingPlayer, GAMMA_THE_MAGNET_WARRIOR) == 0) {
        return 0;
    }
    return 2;
}
