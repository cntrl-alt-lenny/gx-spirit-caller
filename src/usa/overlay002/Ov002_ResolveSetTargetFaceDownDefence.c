#include "../game/ov002_effect_steps.h"
#include "../game/ov002_resolve.h"

int Ov002_ResolveSetTargetFaceDownDefence(Ov002Effect *effect, Ov002Effect *unusedPrevious) {
    if (effect->effectNegated != 0) {
        return 0;
    }
    if (Ov002_IsTargetStillThere(effect, 0, 0) != 0) {
        u16 raw = Ov002_GetTargetSlot(effect, 0);
        int player = raw & 0xff;
        int location = ((unsigned int)raw << 16) >> 16;
        int slot = (location >> 8) & 0xff;
        if (Ov002_EffectStillFitsSlot(effect, player, slot) != 0) {
            Ov002_TrySetFaceDownDefence(effect, player, slot);
        }
    }
    return 0;
}
