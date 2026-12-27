#include "../game/ov002_effect_steps.h"

extern int Ov002_CanChangeControl(int self, int idx, unsigned short id);

int Ov002_FitsSlotExchangeControl(Ov002Effect *effect, int player, int targetSlot) {
    char *row;
    Ov002CardWord *slot;

    if (targetSlot >= 5) {
        return 0;
    }
    row = ((char *)&DUEL) + (player & 1) * (int)sizeof(Ov002Player);
    slot = (Ov002CardWord *)(row + targetSlot * (int)sizeof(Ov002Slot) + 0x30);

    if (slot->id == 0) {
        return 0;
    }
    if (Ov002_CanChangeControl(player, targetSlot, effect->id) == 0) {
        return 0;
    }
    return func_ov002_021c1d64(effect, player, targetSlot) == 0;
}
