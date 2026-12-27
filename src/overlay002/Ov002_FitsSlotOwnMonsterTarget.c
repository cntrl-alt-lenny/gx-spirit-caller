#include "game/ov002_effect_steps.h"

int Ov002_FitsSlotOwnMonsterTarget(Ov002Effect *effect, int player, int slot) {
    Ov002Slot *sr = &SLOT(player, slot);

    if (sr->card.id == 0) {
        return 0;
    }
    if (player != effect->player) {
        return 0;
    }
    if (slot >= MONSTER_SLOTS) {
        return 0;
    }
    if (func_ov002_021c1ef0(effect, player, slot) == 0) {
        return 0;
    }
    return func_ov002_021c1e44(effect, player, slot) == 0;
}
