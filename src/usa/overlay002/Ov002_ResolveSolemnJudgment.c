#include "../game/ov002_chain.h"

extern void Ov002_DisableSlotCopyAndShowNegation(int player, int area, int copy);
extern int Ov002_DestroyNegatedSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_ResolveNegateAndDestroySummon(Ov002Effect *effect);

/* Stops the previous link of the chain or, without one, a summon. */
int Ov002_ResolveSolemnJudgment(Ov002Effect *effect, Ov002Effect *previous) {
    if (previous == 0) {
        goto null_case;
    }
    Ov002_DisableSlotCopyAndShowNegation(previous->player, previous->slot, previous->copy);

    previous->activationNegated = 1;
    previous->effectNegated = previous->activationNegated;
    previous->sendToGrave = previous->effectNegated;

    Ov002_DestroyNegatedSlot(effect, previous->player, previous->slot);
    goto ret0;
null_case:
    return Ov002_ResolveNegateAndDestroySummon(effect);
ret0:
    return 0;
}
