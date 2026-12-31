#include "ov002_core.h"

struct Ov002Effect;

/* Adds one counter to the target if it is still there and still fits. */
int Ov002_ResolveApprenticeMagician(struct Ov002Effect *self) {
    if (Ov002_IsTargetStillThere(self, 0, 0) != 0) {
        int target = Ov002_GetTargetSlot(self, 0);
        int player = target & 0xff;
        int slot = ((unsigned short)target >> 8) & 0xff;

        if (Ov002_EffectStillFitsSlot(self, player, slot) != 0) {
            Ov002_QueueChangeCappedCounters(player, slot, 1);
        }
    }
    return 0;
}
