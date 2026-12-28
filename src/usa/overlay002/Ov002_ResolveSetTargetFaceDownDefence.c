#include "../game/ov002_effect_steps.h"

extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern void Ov002_TrySetFaceDownDefence(Ov002Effect *effect, int player, int slot);

int Ov002_ResolveSetTargetFaceDownDefence(Ov002Effect *effect, Ov002Effect *unusedPrevious) {
    if (effect->effectNegated != 0) {
        return 0;
    }
    if (Ov002_IsTargetStillThere(effect, 0, 0) == 0) {
        goto done;
    }
    {
        u16 raw = Ov002_GetTargetSlot(effect, 0);
        int lo = raw & 0xff;
        int zx = (unsigned int)(raw << 16) >> 16;
        int hi = (zx >> 8) & 0xff;
        if (Ov002_EffectStillFitsSlot(effect, lo, hi) == 0) {
            goto done;
        }
        Ov002_TrySetFaceDownDefence(effect, lo, hi);
    }
done:
    return 0;
}
