#include "../game/ov002_effect_steps.h"

extern int Ov002_SlotHasCurrentTurnEffect(int player, int slot, int effectId);
extern int Ov002_CanActivateSendSelfToLevelUp(Ov002Effect *, Ov002Effect *previous);

int Ov002_CanActivateLevelUpWithTurnMark(Ov002Effect *effect, Ov002Effect *context) {
    if (Ov002_SlotHasCurrentTurnEffect(effect->player, effect->slot, EFFECT_KEY_LEVEL_UP) == 0) {
        return 0;
    }
    return Ov002_CanActivateSendSelfToLevelUp(effect, context);
}
