#include "../game/ov002_effect_steps.h"

extern int Ov002_CanChangeControl(int self, int idx, int id);

int Ov002_FitsSlotTakeControlTarget(Ov002Effect *effect, int player, int slot) {
    Ov002Slot *row;

    if (player == effect->player) {
        return 0;
    }
    if (slot >= MONSTER_SLOTS) {
        return 0;
    }
    row = &SLOT(player, slot);
    if (row->card.id == 0) {
        return 0;
    }
    if (func_ov002_021c1e10(effect, player, slot) == 0) {
        return 0;
    }
    if (Ov002_CanChangeControl(player, slot, effect->id) == 0) {
        return 0;
    }
    return func_ov002_021c1d64(effect, player, slot) == 0;
}
