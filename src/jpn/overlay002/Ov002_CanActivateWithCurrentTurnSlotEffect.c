#include "../game/ov002_effect.h"
#include "../game/ov002_slot_effects.h"

int Ov002_CanActivateWithCurrentTurnSlotEffect(Ov002Effect *effect) {
    return Ov002_SlotHasCurrentTurnEffect(effect->player, effect->slot, effect->id);
}
