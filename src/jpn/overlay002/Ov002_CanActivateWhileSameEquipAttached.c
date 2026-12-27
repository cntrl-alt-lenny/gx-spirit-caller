#include "../game/ov002_effect_steps.h"

extern int Ov002_GetEquippedSlot(int player, int slot);

int Ov002_CanActivateWhileSameEquipAttached(Ov002Effect *effect) {
    if (effect->copy != COPY(SLOT(effect->player, effect->slot).card)) {
        return 0;
    }
    return Ov002_GetEquippedSlot(effect->player, effect->slot) != 0xffff;
}
