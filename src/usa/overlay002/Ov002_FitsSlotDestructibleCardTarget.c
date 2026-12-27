#include "../game/ov002_effect_steps.h"

int Ov002_FitsSlotDestructibleCardTarget(Ov002Effect *effect, int player, int slot) {
    char *row = ((char *)&DUEL) + (player & 1) * (int)sizeof(Ov002Player) + slot *
            (int)sizeof(Ov002Slot);

    if (((Ov002CardWord *)(row + 0x30))->id == 0) {
        return 0;
    }
    if (func_ov002_021c1e10(effect, player, slot) == 0) {
        return 0;
    }
    if (func_ov002_021c1d64(effect, player, slot) != 0) {
        return 0;
    }
    return func_ov002_021c1fa4(effect, player, slot, 1) != 0;
}
