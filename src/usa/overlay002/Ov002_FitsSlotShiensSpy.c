#include "../game/ov002_effect_steps.h"

extern int Ov002_CanChangeControl(int player, int slot, int cardId);

/* One of the player's monsters whose control can change. It must be face up when it is chosen,
 * but not when the target is checked again. */
int Ov002_FitsSlotShiensSpy(Ov002Effect *effect, int player, int slot) {
    if (effect->player != player) {
        return 0;
    }
    if (slot >= MONSTER_SLOTS) {
        return 0;
    }
    if (SLOT(player, slot).card.id == 0) {
        return 0;
    }
    if (Ov002_CanTargetSlot(effect, player, slot) == 0) {
        return 0;
    }
    if (Ov002_CanChangeControl(player, slot, effect->id) == 0) {
        return 0;
    }
    if (Ov002_IsSlotUnaffectedByEffect(effect, player, slot) != 0) {
        return 0;
    }
    if (EFFECTS.recheckingSlot == 0) {
        if (SLOT(player, slot).faceUp == 0) {
            return 0;
        }
    }
    return 1;
}
