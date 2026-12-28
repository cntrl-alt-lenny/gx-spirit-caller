#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

extern int Ov002_CanActivateSendSelfToLevelUp(Ov002Effect *, Ov002Effect *previous);

int Ov002_CanActivateLevelUpWithSlotFlagsClear(Ov002Effect *effect, Ov002Effect *context) {
    unsigned int flags = *(unsigned int *)(gOv002_Duel_SlotFlags + (effect->player & 1) *
            (int)sizeof(Ov002Player) +
            effect->slot * (int)sizeof(Ov002Slot));
    if ((flags >> 16) & 1) {
        return 0;
    }
    if ((flags >> 18) & 1) {
        return 0;
    }
    if ((flags >> 17) & 1) {
        return 0;
    }
    if ((flags >> 19) & 1) {
        return 0;
    }
    return Ov002_CanActivateSendSelfToLevelUp(effect, context);
}
