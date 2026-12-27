#include "../game/ov002_effect_steps.h"

extern unsigned short data_ov002_022cf0c2[];

int Ov002_FitsSlotOpposingAttackPosition(Ov002Effect *effect, int targetPlayer, int targetSlot) {
    int player;
    char *slotBase;
    Ov002CardWord *slot;

    if (targetSlot >= 5) {
        return 0;
    }
    player = targetPlayer & 1;
    slotBase = ((char *)&DUEL) + player * (int)sizeof(Ov002Player);
    slotBase = slotBase + targetSlot * (int)sizeof(Ov002Slot);
    slot = (Ov002CardWord *)(slotBase + 0x30);

    if (slot->id == 0) {
        return 0;
    }
    if (targetPlayer == effect->player) {
        return 0;
    }
    return *(unsigned short *)((char *)data_ov002_022cf0c2 + player * (int)sizeof(Ov002Player) +
            targetSlot * (int)sizeof(Ov002Slot)) == 0;
}
