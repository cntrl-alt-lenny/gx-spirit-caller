#include "ov002_core.h"

extern int Ov002_IsNormalMonsterInSlot(int player, int slot);
extern int Ov002_GetSlotLevel(int player, int slot);

struct Ov002Effect;
int Ov002_FitsSlotTheLawOfTheNormal(struct Ov002Effect *unusedEffect, int player, int idx) {
    struct Ov002Slot *slot;
    int row;

    if (idx >= 5) {
        return 0;
    }

    row = (player & 1) * 0x868;
    slot = (struct Ov002Slot *)(gOv002_Duel + row + 0x30 + idx * 20);
    if (slot->id == 0) {
        return 0;
    }
    if (*(u16 *)(gOv002_Duel_SlotActive + row + idx * 20) == 0) {
        return 0;
    }
    if (Ov002_IsNormalMonsterInSlot(player, idx) == 0) {
        return 0;
    }
    if (Ov002_GetSlotLevel(player, idx) <= 2) {
        return 1;
    }
    return 0;
}
