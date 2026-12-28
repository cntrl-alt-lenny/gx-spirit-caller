#include "../game/ov002_effect_steps.h"

extern void Ov002_QueueSetSlotFlag(int player, int slot, int bit, int enabled);

/* Bit 6 of the slot's flags stops the card's effect. It is set if this effect was negated and
 * cleared if not, as long as the slot still holds the same copy. */
int Ov002_ResolveSkillDrain(Ov002Effect *effect) {
    int slot = effect->slot;

    if (effect->copy != COPY(SLOT(effect->player, slot).card)) {
        return 0;
    }
    Ov002_QueueSetSlotFlag(effect->player, slot, 6, effect->effectNegated);
    return 0;
}
