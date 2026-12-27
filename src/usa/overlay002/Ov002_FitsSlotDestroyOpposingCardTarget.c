#include "../game/ov002_effect_steps.h"

int Ov002_FitsSlotDestroyOpposingCardTarget(Ov002Effect *effect, int player, int targetSlot) {
    Ov002CardWord *slot = &SLOT(player, targetSlot).card;

    if (slot->id == 0) {
        return 0;
    }
    if (player == effect->player) {
        return 0;
    }
    if (func_ov002_021c1e10(effect, player, targetSlot) == 0) {
        return 0;
    }
    if (func_ov002_021c1d64(effect, player, targetSlot) != 0) {
        return 0;
    }
    return (func_ov002_021c1fa4(effect, player, targetSlot, 1) != 0) ? 1 : 0;
}
