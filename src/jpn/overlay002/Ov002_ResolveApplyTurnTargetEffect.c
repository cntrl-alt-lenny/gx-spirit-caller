#include "../game/ov002_effect_steps.h"

int Ov002_ResolveApplyTurnTargetEffect(Ov002Effect *effect) {
    int target;

    if (Ov002_IsTargetStillThere(effect, 0, &target) != 0) {
        int player = target & 0xff;
        unsigned short location = (unsigned short)target;
        int slot = ((int)location >> 8) & 0xff;
        if (Ov002_EffectStillFitsSlot(effect, player, slot) != 0) {
            unsigned short effectId = effect->id;
            int flag = 0;
            if (effectId == GUARD_PENALTY) {
                flag = effect->player;
            }
            Ov002_QueueAddSlotEffect(player, slot, effectId, 1, (unsigned short)flag);
        }
    }
    return 0;
}
