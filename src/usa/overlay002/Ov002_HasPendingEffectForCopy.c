#include "../game/ov002_chain.h"

/* Whether an effect of this copy waits to join the chain. */
int Ov002_HasPendingEffectForCopy(int copy) {
    int i = 0;
    Ov002Effect *pending = EFFECTS.pending;
    u32 count = EFFECTS.pendingCount;

    for (; i < count; i++) {
        if (copy == pending->copy) {
            return 1;
        }
        pending++;
    }
    return 0;
}
