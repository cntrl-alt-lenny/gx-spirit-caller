#include "../game/ov002_effect_steps.h"

extern int Ov002_CanChangeControl(int player, int slot, int cardId);

int Ov002_FitsSlotExchangeControl(Ov002Effect *effect, int player, int slot) {
    if (slot >= MONSTER_SLOTS) {
        return 0;
    }
    if (SLOT(player, slot).card.id == 0) {
        return 0;
    }
    if (Ov002_CanChangeControl(player, slot, effect->id) == 0) {
        return 0;
    }
    return Ov002_IsSlotUnaffectedByEffect(effect, player, slot) == 0;
}
