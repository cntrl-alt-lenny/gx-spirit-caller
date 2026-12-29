#include "../game/ov002_chain.h"
#include "../game/ov002_recheck.h"

int Ov002_RunChainsAndEvents(void) {
    if (EFFECTS.building != 0) {
        return Ov002_BuildChain();
    }
    if (EFFECTS.resolving != 0) {
        return Ov002_ResolveChain();
    }
    if (Ov002_RecheckFieldEffects() != 0) {
        return 1;
    }
    if (EFFECTS.pendingCount != 0) {
        return Ov002_StartPendingChain();
    }
    if (EFFECTS.awaitingReply == 0) {
        return 0;
    }
    return Ov002_RunEventReplies();
}
