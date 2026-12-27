#include "game/ov002_effect_steps.h"

int Ov002_FitsSlotDestructibleCardTarget(Ov002Effect *effect, int player, int slot) {
    char *row = ((char *)&DUEL) + (player & 1) * (int)sizeof(Ov002Player) + slot *
            (int)sizeof(Ov002Slot);

    if (((Ov002CardWord *)(row + 0x30))->id == 0) {
        return 0;
    }
    if (func_ov002_021c1ef0(effect, player, slot) == 0) {
        return 0;
    }
    if (func_ov002_021c1e44(effect, player, slot) != 0) {
        return 0;
    }
    return func_ov002_021c2084(effect, player, slot, 1) != 0;
}
