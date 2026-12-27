#include "../game/ov002_effect_steps.h"

extern int Card_IsToken(int id);

int Ov002_FitsSlotAffectedToken(Ov002Effect *effect, int player, int targetSlot) {
    Ov002CardWord *slot = (Ov002CardWord *)(((char *)&DUEL) + (player & 1) *
            (int)sizeof(Ov002Player) +
            targetSlot * (int)sizeof(Ov002Slot) + 0x30);
    int id = slot->id;

    if (id == 0) {
        return 0;
    }
    if (Card_IsToken(id) == 0) {
        return 0;
    }
    return func_ov002_021c1d64(effect, player, targetSlot) == 0;
}
