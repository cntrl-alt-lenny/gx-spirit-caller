#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_activation_summon.h"

int Ov002_CanActivateLevelUpWithSlotFlagsClear(Ov002Effect *effect, Ov002Effect *context) {
    unsigned int flags = gOv002_Duel.players[effect->player & 1].slots[effect->slot].flags;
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
