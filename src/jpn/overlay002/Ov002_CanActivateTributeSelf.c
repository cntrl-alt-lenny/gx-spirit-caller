#include "../game/ov002_effect_steps.h"
#include "../game/ov002_summon_rules.h"

int Ov002_CanActivateTributeSelf(Ov002Effect *effect) {
    return Ov002_CanTribute(effect->player ^ effect->swapPlayer, effect->player, effect->slot) != 0;
}
