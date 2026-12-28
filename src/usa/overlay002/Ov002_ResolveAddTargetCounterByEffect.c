#include "../game/ov002_effect_steps.h"

extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern void Ov002_QueueChangeCountersByEffect(int player, int slot, int amount, int effectId);

int Ov002_ResolveAddTargetCounterByEffect(Ov002Effect *effect) {
    unsigned int target;
    unsigned short location;
    int player, slot;

    if (Ov002_IsTargetStillThere(effect, 0, 0) == 0) {
        goto fail;
    }
    target = Ov002_GetTargetSlot(effect, 0);
    player = target & 0xff;
    location = (unsigned short)target;
    slot = (location >> 8) & 0xff;
    if (Ov002_EffectStillFitsSlot(effect, player, slot) == 0) {
        goto fail;
    }
    Ov002_QueueChangeCountersByEffect(player, slot, 1, 0x1a90);
fail:
    return 0;
}
