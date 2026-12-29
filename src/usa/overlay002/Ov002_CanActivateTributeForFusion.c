#include "../game/ov002_effect_steps.h"
#include "../game/ov002_summon_rules.h"

int Ov002_CanActivateTributeForFusion(Ov002Effect *effect) {
    if (Ov002_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    if (Ov002_CanTribute(effect->player, effect->player, effect->slot) == 0) {
        return 0;
    }
    if (Ov002_CountListableCards(effect->player, effect->id, 0) != 0) {
        return 2;
    }
    return 0;
}
