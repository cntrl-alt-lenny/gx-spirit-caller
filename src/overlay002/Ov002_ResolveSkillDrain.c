#include "game/ov002_effect_steps.h"
#include "game/ov002_queue.h"

/* Bit 6 of the slot's flags stops the card's effect. It is set if this effect was negated and
 * cleared if not, as long as the slot still holds the same copy. */
int Ov002_ResolveSkillDrain(Ov002Effect *effect) {
    int slot = effect->slot;

    if (effect->copy != COPY(SLOT(effect->player, slot).card)) {
        return 0;
    }
    Ov002_QueueSetSlotFlag(effect->player, slot, SLOT_EFFECTS_DISABLED_BIT, effect->effectNegated);
    return 0;
}
