#include "../game/ov002_effect_steps.h"

int Ov002_FitsSlotOwnAffectedMonster(Ov002Effect *effect, int player, int targetSlot) {
    if (effect->player != player) {
        return 0;
    }
    if (targetSlot >= 5) {
        return 0;
    }
    Ov002CardWord *slot = (Ov002CardWord *)(((char *)&DUEL) + (player & 1) *
            (int)sizeof(Ov002Player) +
            targetSlot * (int)sizeof(Ov002Slot) + 0x30);
    if (slot->id == 0) {
        return 0;
    }
    return func_ov002_021c1d64(effect, player, targetSlot) == 0;
}
