#include "../game/ov002_effect_steps.h"

int Ov002_FitsSlotDestroyMonsterTarget(Ov002Effect *effect, int player, int targetSlot) {
    Ov002CardWord *slot;

    if (targetSlot >= 5) {
        return 0;
    }
    slot = (Ov002CardWord *)(((char *)&DUEL) + (player & 1) * (int)sizeof(Ov002Player) +
            targetSlot * (int)sizeof(Ov002Slot) +
            0x30);
    if (slot->id == 0) {
        return 0;
    }
    if (func_ov002_021c1d64(effect, player, targetSlot) != 0) {
        return 0;
    }
    if (func_ov002_021c1e10(effect, player, targetSlot) == 0) {
        return 0;
    }
    return func_ov002_021c1fa4(effect, player, targetSlot, 1) != 0;
}
