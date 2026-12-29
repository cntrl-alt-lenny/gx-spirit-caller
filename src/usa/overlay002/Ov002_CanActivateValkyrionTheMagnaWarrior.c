#include "../game/ov002_effect.h"
#include "game/ov002_effect_cards.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_summon_rules.h"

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
    if (Ov002_CountInGraveByExactId(actingPlayer, ALPHA_THE_MAGNET_WARRIOR) == 0) {
        return 0;
    }
    if (Ov002_CountInGraveByExactId(actingPlayer, BETA_THE_MAGNET_WARRIOR) == 0) {
        return 0;
    }
    if (Ov002_CountInGraveByExactId(actingPlayer, GAMMA_THE_MAGNET_WARRIOR) == 0) {
        return 0;
    }
    return 2;
}
