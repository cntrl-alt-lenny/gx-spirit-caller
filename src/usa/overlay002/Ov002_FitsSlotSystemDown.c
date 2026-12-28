#include "../game/ov002_effect_steps.h"

/* An opponent's face-up monster of type 7 that is affected. */
int Ov002_FitsSlotSystemDown(Ov002Effect *effect, int player, int slot) {
    if (slot >= MONSTER_SLOTS) {
        return 0;
    }
    if (player == effect->player) {
        return 0;
    }
    if (SLOT(player, slot).card.id == 0) {
        return 0;
    }
    if (SLOT(player, slot).faceUp == 0) {
        return 0;
    }
    if (Ov002_GetSlotType(player, slot) != 7) {
        return 0;
    }
    return Ov002_IsSlotUnaffectedByEffect(effect, player, slot) == 0;
}
