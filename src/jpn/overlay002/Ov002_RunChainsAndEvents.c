#include "../game/ov002_chain.h"

extern int Ov002_BuildChain(void);
extern int Ov002_ResolveChain(void);
extern int Ov002_RecheckFieldEffects(void);
extern int Ov002_StartPendingChain(void);
extern int Ov002_RunEventReplies(void);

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
