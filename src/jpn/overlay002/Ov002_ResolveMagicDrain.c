#include "../game/ov002_effect_steps.h"
#include "../game/ov002_costs.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_request.h"

extern unsigned int Card_GetType(int id);

/* Unless the opponent discards, Magic Drain negates the previous Spell activation
 * and tries to destroy the card in its slot. */
int Ov002_ResolveMagicDrain(Ov002Effect *effect, Ov002Effect *previous) {
    if (effect->effectNegated) {
        return 0;
    }

    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (Ov002_HasDiscardCostCards(1 - effect->player, 1, 0, 0, 1) == 0) {
            return 0x7e;
        }
        Ov002_RequestCardPrompt(1 - effect->player, effect->id);
        return 0x7f;

    case 0x7f:
        if (DUEL.replyValues[0] == 0) {
            return 0x7e;
        }
        Ov002_RequestMagicDrainDiscard(1 - effect->player, 1, 7, 1);
        return 0;

    case 0x7e:
        if (previous != 0 && Card_GetType(previous->id) == CARD_TYPE_SPELL) {
            previous->activationNegated = 1;
            previous->effectNegated = previous->activationNegated;
            previous->sendToGrave = previous->effectNegated;
            Ov002_DisableSlotCopyAndShowNegation(previous->player, previous->slot, previous->copy);
            Ov002_DestroyNegatedSlot(effect, previous->player, previous->slot);
        }
        return 0;
    }
    return 0;
}
