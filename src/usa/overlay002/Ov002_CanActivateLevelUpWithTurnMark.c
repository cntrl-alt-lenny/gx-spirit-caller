#include "../game/ov002_effect_steps.h"
#include "../game/ov002_activation_summon.h"

int Ov002_CanActivateLevelUpWithTurnMark(Ov002Effect *effect, Ov002Effect *context) {
    if (Ov002_SlotHasCurrentTurnEffect(effect->player, effect->slot, EFFECT_KEY_LEVEL_UP) == 0) {
        return 0;
    }
    return Ov002_CanActivateSendSelfToLevelUp(effect, context);
}
