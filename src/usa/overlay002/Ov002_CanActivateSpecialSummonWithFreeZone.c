#include "../game/ov002_effect_steps.h"
#include "../game/ov002_activation_summon.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_summon_rules.h"

int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect, Ov002Effect *unusedContext) {
    int player = effect->player ^ effect->swapPlayer;

    if (Ov002_CountFreeMonsterZonesFor(effect, player) == 0) {
        return 0;
    }
    return Ov002_CanSpecialSummon(player) != 0;
}
