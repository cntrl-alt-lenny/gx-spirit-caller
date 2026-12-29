#include "../game/ov002_chain.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_resolve_summon.h"

/* Stops the previous link of the chain or, without one, a summon. */
int Ov002_ResolveSolemnJudgment(Ov002Effect *effect, Ov002Effect *previous) {
    if (previous != 0) {
        Ov002_DisableSlotCopyAndShowNegation(previous->player, previous->slot, previous->copy);

        previous->activationNegated = 1;
        previous->effectNegated = previous->activationNegated;
        previous->sendToGrave = previous->effectNegated;

        Ov002_DestroyNegatedSlot(effect, previous->player, previous->slot);
    } else {
        return Ov002_ResolveNegateAndDestroySummon(effect);
    }
    return 0;
}
