#include "../game/ov002_effect_steps.h"

extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);

int Ov002_ResolveApplyKindThreeToTarget(Ov002Effect *effect) {
    int target;
    int player, slot;

    if (Ov002_IsTargetStillThere(effect, 0, 0) == 0) {
        goto done;
    }
    target = Ov002_GetTargetSlot(effect, 0);
    player = target & 0xff;
    slot = ((unsigned short)target >> 8) & 0xff;
    if (Ov002_EffectStillFitsSlot(effect, player, slot) == 0) {
        goto done;
    }
    Ov002_QueueAddSlotEffect(player, slot, effect->id, 3, 0);
done:
    return 0;
}
