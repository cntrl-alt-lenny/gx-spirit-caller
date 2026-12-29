#include "../game/ov002_effect_steps.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_resolve_moves.h"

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
