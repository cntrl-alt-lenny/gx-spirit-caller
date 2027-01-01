#include "game/ov002_effect.h"
#include "game/ov002_effects.h"
#include "game/ov002_slot_effects.h"

/* The card is not linked to another card as its equipment. */
int Ov002_CanActivateWhileUnequipped(Ov002Effect *effect) {
    return Ov002_GetEquippedSlot(effect->player, effect->slot) == NO_LINK;
}
