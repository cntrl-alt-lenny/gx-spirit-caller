#include "../game/ov002_effect_steps.h"

extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_RemoveSlotFromPlay(Ov002Effect *effect, int player, int slot, int flags);

int Ov002_ResolveRemoveTargetFromPlay(Ov002Effect *effect) {
    int out;

    if (Ov002_IsTargetStillThere(effect, 0, &out) != 0) {
        int lo = out & 0xff;
        int hi = ((u16)out >> 8) & 0xff;
        if (Ov002_EffectStillFitsSlot(effect, lo, hi) != 0) {
            Ov002_RemoveSlotFromPlay(effect, lo, hi, 0);
        }
    }
    return 0;
}
