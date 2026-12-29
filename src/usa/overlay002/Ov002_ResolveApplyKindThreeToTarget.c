#include "../game/ov002_effect_steps.h"
#include "../game/ov002_resolve.h"

int Ov002_ResolveApplyKindThreeToTarget(Ov002Effect *effect) {
    int target;
    int player, slot;

    if (Ov002_IsTargetStillThere(effect, 0, 0) != 0) {
        target = Ov002_GetTargetSlot(effect, 0);
        player = target & 0xff;
        slot = ((unsigned short)target >> 8) & 0xff;
        if (Ov002_EffectStillFitsSlot(effect, player, slot) != 0) {
            Ov002_QueueAddSlotEffect(player, slot, effect->id, 3, 0);
        }
    }
    return 0;
}
