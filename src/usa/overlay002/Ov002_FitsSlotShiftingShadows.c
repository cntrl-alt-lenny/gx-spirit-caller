#include "../game/ov002_effect_steps.h"

/* An own face-down Defense Position monster that the effect reaches. */
int Ov002_FitsSlotShiftingShadows(Ov002Effect *effect, int player, int slot) {
    if (slot >= MONSTER_SLOTS) {
        return 0;
    }
    if (SLOT(player, slot).card.id == 0) {
        return 0;
    }
    if (player != effect->player) {
        return 0;
    }
    if (SLOT(player, slot).faceUp != 0) {
        return 0;
    }
    if (SLOT(player, slot).battlePosition == 0) {
        return 0;
    }
    return Ov002_IsSlotUnaffectedByEffect(effect, player, slot) == 0;
}
