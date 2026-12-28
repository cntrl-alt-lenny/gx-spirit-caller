#include "../game/ov002_effect_steps.h"

int Ov002_FitsSlotFaceDownMonster(Ov002Effect *unusedEffect, int player, int targetSlot) {
    if (targetSlot >= MONSTER_SLOTS) {
        return 0;
    }
    if (SLOT(player, targetSlot).card.id == 0) {
        return 0;
    }
    return SLOT(player, targetSlot).faceUp == 0;
}
