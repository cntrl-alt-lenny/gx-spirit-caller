#include "game/ov002_effect_steps.h"
#include "game/ov002_activation_summon.h"
#include "game/ov002_card_search.h"

int Ov002_CanActivateStandbySelfRevival(Ov002Effect *effect, Ov002Effect *context) {
    if (effect->event == EVENT_STANDBY) {
        if (Ov002_CanActivateSpecialSummonWithFreeZone(effect, context) == 0) {
            return 0;
        }
        return Ov002_FindInGrave(effect->player, effect->copy) >= 0;
    }
    return 0;
}
