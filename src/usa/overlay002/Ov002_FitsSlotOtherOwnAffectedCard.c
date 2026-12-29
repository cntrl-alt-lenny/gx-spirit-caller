#include "../game/ov002_effect_steps.h"
#include "../game/ov002_target_slot.h"

/* Any card of the effect's player that is not its source and not immune to it. */
int Ov002_FitsSlotOtherOwnAffectedCard(Ov002Effect *effect, int player, int slot) {
    if (effect->player != player) {
        return 0;
    }
    if (SLOT(player, slot).card.id == 0) {
        return 0;
    }
    if (COPY(SLOT(player, slot).card) == effect->copy) {
        return 0;
    }
    return Ov002_IsSlotUnaffectedByEffect(effect, player, slot) == 0;
}
