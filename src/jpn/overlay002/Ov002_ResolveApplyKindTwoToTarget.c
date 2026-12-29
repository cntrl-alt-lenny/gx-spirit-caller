#include "../game/ov002_effect_steps.h"
#include "../game/ov002_effects.h"
#include "../game/ov002_resolve.h"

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
