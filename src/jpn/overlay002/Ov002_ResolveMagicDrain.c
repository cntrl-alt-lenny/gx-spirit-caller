#include "../game/ov002_effect_steps.h"

extern unsigned int Card_GetType(int id);
extern void Ov002_DisableSlotCopyAndShowNegation(int player, int area, int copy);
extern int Ov002_DestroyNegatedSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_HasDiscardCostCards(int player, int count, int excludedCopy, int monstersOnly,
        int spellsOnly);
extern void Ov002_RequestMagicDrainDiscard(int player, int count, int category, int opposingEffect);
extern void Ov002_RequestCardPrompt(int player, int effectId);

/* The other player may discard to keep the previous link, a Spell Card. Without that discard it
 * is negated and destroyed. The gotos keep the original block order. */
int Ov002_ResolveMagicDrain(Ov002Effect *effect, Ov002Effect *previous) {
    if (effect->effectNegated) {
        return 0;
    }

    if (EFFECTS.resolveResult == 0x7e) {
        goto state_7e;
    }
    if (EFFECTS.resolveResult == 0x7f) {
        goto state_7f;
    }
    if (EFFECTS.resolveResult != RESOLVE_BEGIN) {
        goto ret_zero;
    }

    if (Ov002_HasDiscardCostCards(1 - effect->player, 1, 0, 0, 1) == 0) {
        return 0x7e;
    }
    Ov002_RequestCardPrompt(1 - effect->player, effect->id);
    return 0x7f;

state_7f:
    if (DUEL.replyValues[0] == 0) {
        return 0x7e;
    }
    Ov002_RequestMagicDrainDiscard(1 - effect->player, 1, 7, 1);
    return 0;

state_7e:
    if (previous == 0) {
        goto state_7e_ret0;
    }
    if (Card_GetType(previous->id) != CARD_TYPE_SPELL) {
        goto state_7e_ret0;
    }
    previous->activationNegated = 1;
    previous->effectNegated = previous->activationNegated;
    previous->sendToGrave = previous->effectNegated;
    Ov002_DisableSlotCopyAndShowNegation(previous->player, previous->slot, previous->copy);
    Ov002_DestroyNegatedSlot(effect, previous->player, previous->slot);
state_7e_ret0:
    return 0;

ret_zero:
    return 0;
}
