#include "../game/ov002_effect.h"

extern int Ov002_SlotHasCurrentTurnEffect(int player, int slot, int effectId);

int Ov002_CanActivateWithCurrentTurnSlotEffect(Ov002Effect *effect) {
    return Ov002_SlotHasCurrentTurnEffect(effect->player, effect->slot, effect->id);
}
