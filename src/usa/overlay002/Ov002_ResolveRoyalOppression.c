#include "../game/ov002_chain.h"

/* Switches a slot's effects off if the slot still holds this copy. */
extern void Ov002_DisableSlotCopyAndShowNegation(int player, int area, int copy);
/* Requests the destruction of the card in a slot, whichever copy it is. */
extern int Ov002_DestroyNegatedSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_ResolveNegateAndDestroySummon(Ov002Effect *effect);

/* targets[2], set by Ov002_StartOfferEffectAndApplyCost, is 0 if the effect is not to be applied.
 * The effect stops the previous link of the chain or, without one, a summon. */
int Ov002_ResolveRoyalOppression(Ov002Effect *effect, Ov002Effect *previous) {
    if (effect->targets[2] == 0) {
        return 0;
    }
    if (previous != 0) {
        previous->effectNegated = 1;
        Ov002_DisableSlotCopyAndShowNegation(previous->player, previous->slot, previous->copy);
        Ov002_DestroyNegatedSlot(effect, previous->player, previous->slot);
    } else {
        return Ov002_ResolveNegateAndDestroySummon(effect);
    }
    return 0;
}
