#include "../game/ov002_effect_steps.h"

extern unsigned char data_ov002_022cf0c2[];

int Ov002_FitsSlotDestroyDefenceMonster(Ov002Effect *effect, int player, int targetSlot) {
    if (targetSlot > 4) {
        return 0;
    }
    int playerOffset = (player & 1) * (int)sizeof(Ov002Player);
    Ov002CardWord *slot = (Ov002CardWord *)(((char *)&DUEL) + playerOffset + 0x30 + targetSlot *
            0x14);
    if (slot->id == 0) {
        return 0;
    }
    if (*(unsigned short *)((char *)data_ov002_022cf0c2 + playerOffset + targetSlot *
            (int)sizeof(Ov002Slot)) == 0) {
        return 0;
    }
    if (func_ov002_021c1e10(effect, player, targetSlot) == 0) {
        return 0;
    }
    if (func_ov002_021c1fa4(effect, player, targetSlot, 1) == 0) {
        return 0;
    }
    return func_ov002_021c1d64(effect, player, targetSlot) == 0;
}
