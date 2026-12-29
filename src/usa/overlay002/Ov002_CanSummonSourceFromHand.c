#include "../game/ov002_effect_steps.h"
#include "../game/ov002_activation_summon.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_summon_rules.h"

/* The effect's own copy must still be in the hand, with a free zone for its summon. */
int Ov002_CanSummonSourceFromHand(Ov002Effect *effect, Ov002Effect *context) {
    if (Ov002_FindInHand(effect->player, effect->copy) < 0) {
        return 0;
    }
    return Ov002_CanActivateSpecialSummonWithFreeZone(effect, context);
}
