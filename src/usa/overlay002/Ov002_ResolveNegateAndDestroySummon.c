#include "../game/ov002_effect_steps.h"
#include "../game/ov002_summon.h"

/* Switches a slot's effects off if the slot still holds this copy. */
extern void Ov002_DisableSlotCopyAndShowNegation(int player, int area, int copy);
/* Requests the destruction of the card in a slot, whichever copy it is. */
extern int Ov002_DestroyNegatedSlot(Ov002Effect *effect, int player, int slot);

/* The effect answers a summon, so its value holds the summon event. */
int Ov002_ResolveNegateAndDestroySummon(Ov002Effect *effect) {
    Ov002SummonEvent *summon = (Ov002SummonEvent *)&effect->value;

    if (SLOT(summon->player, summon->slot).card.id != 0) {
        Ov002_DisableSlotCopyAndShowNegation(summon->player, summon->slot, summon->copy);
        Ov002_DestroyNegatedSlot(effect, summon->player, summon->slot);
    }
    return 0;
}
