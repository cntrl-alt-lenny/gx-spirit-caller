#include "../game/ov002_effect_steps.h"

extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_TryAddSlotEffect(Ov002Effect *effect, int player, int slot, u16 keyOrSource,
        u16 kindAndParameter, u16 value);

int Ov002_ResolveApplyKindTwoToTarget(Ov002Effect *effect) {
    int target;
    unsigned short location;
    int player, slot;

    if (Ov002_IsTargetStillThere(effect, 0, &target) != 0) {
        location = (unsigned short)target;
        player = target & 0xff;
        slot = (location >> 8) & 0xff;
        if (Ov002_EffectStillFitsSlot(effect, player, slot) != 0) {
            Ov002_TryAddSlotEffect(effect, player, slot, effect->id, 2, 0);
        }
    }
    return 0;
}
