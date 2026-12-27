#include "../game/ov002_chain.h"

extern void Ov002_CopyDuelBytes(int destination, int source, int size);

int Ov002_StartPendingChain(void) {
    int taken, remaining;

    taken = 0;
    EFFECTS.count = 0;
    for (; taken < EFFECTS.pendingCount; taken++) {
        Ov002_CopyDuelBytes((int)&LINKS[taken], (int)&EFFECTS.pending[taken], sizeof(Ov002Effect));
        EFFECTS.count++;
        /* The original breaks before taken++, leaving the 16th effect pending. */
        if (EFFECTS.count >= MAX_CHAIN_LINKS) {
            break;
        }
    }
    if (taken < EFFECTS.pendingCount) {
        for (remaining = 0; remaining < EFFECTS.pendingCount - taken; remaining++) {
            Ov002_CopyDuelBytes((int)&EFFECTS.pending[remaining],
                    (int)&EFFECTS.pending[taken + remaining], sizeof(Ov002Effect));
        }
    }
    EFFECTS.pendingCount -= taken;
    EFFECTS.building = EFFECTS.count > 0 ? 1 : 0;
    EFFECTS.buildState = 0;
    return 1;
}
