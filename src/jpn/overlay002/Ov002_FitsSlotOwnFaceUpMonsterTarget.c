#include "../game/ov002_effect_steps.h"

int Ov002_FitsSlotOwnFaceUpMonsterTarget(Ov002Effect *effect, int player, int slot) {
    if (player != effect->player) {
        return 0;
    }
    if (slot >= MONSTER_SLOTS) {
        return 0;
    }
    {
        if (SLOT(player, slot).card.id == 0) {
            return 0;
        }
        if (SLOT(player, slot).faceUp == 0) {
            return 0;
        }
    }
    if (func_ov002_021c1e10(effect, player, slot) == 0) {
        return 0;
    }
    return func_ov002_021c1d64(effect, player, slot) == 0;
}
