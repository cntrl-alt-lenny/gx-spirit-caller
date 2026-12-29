#include "../game/ov002_effect_steps.h"
#include "../game/ov002_activation_summon.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_summon_rules.h"

int Ov002_CanActivateRemoveTwoForSummon(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_CanRemoveFromGrave(effect->player, effect->player) == 0) {
        return 0;
    }
    if (Ov002_CountListableCards(effect->player, effect->id, 0) < 2) {
        return 0;
    }
    if (Ov002_CanActivateSpecialSummonWithFreeZone(effect, previous) == 0) {
        return 0;
    }
    return Ov002_IsSummonTypeAndAttributeAllowed(effect->player, 0x15be) != 0;
}
