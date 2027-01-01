#include "game/ov002_effect_steps.h"
#include "game/ov002_activation.h"
#include "game/ov002_activation_summon.h"

int Ov002_CanActivateLevelUpOrHitSetDefender(Ov002Effect *effect, Ov002Effect *context) {
    if (effect->event == EVENT_END_PHASE) {
        return Ov002_CanActivateLevelUpWithTurnMark(effect, context);
    }
    return Ov002_CanActivateAgainstFaceDownDefender();
}
