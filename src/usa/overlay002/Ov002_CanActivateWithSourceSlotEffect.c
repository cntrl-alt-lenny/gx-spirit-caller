#include "../game/ov002_effect_steps.h"
#include "../game/ov002_activation.h"

int Ov002_CanActivateWithSourceSlotEffect(Ov002Effect *effect, Ov002Effect *unusedContext) {
    return Ov002_SlotHasEffect(effect->player, effect->slot, effect->id) != 0;
}
