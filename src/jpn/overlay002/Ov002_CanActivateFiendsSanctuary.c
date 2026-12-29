#include "../game/ov002_effect.h"
#include "game/card_ids.h"
#include "../game/ov002_activation_summon.h"
#include "../game/ov002_summon_rules.h"

int Ov002_CanActivateFiendsSanctuary(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_CanActivateSpecialSummonWithFreeZone(effect, previous) == 0) {
        return 0;
    }
    return Ov002_IsSummonTypeAndAttributeAllowed(effect->player, METAL_FIEND_TOKEN) != 0;
}
