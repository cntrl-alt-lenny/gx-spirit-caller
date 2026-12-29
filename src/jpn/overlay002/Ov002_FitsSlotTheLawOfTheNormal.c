#include "../game/ov002_duel.h"
#include "ov002_core.h"

struct Ov002Effect;
int Ov002_FitsSlotTheLawOfTheNormal(struct Ov002Effect *unusedEffect, int player, int idx) {
    Ov002CardWord *slot;
    int row;

    if (idx >= 5) {
        return 0;
    }

    row = (player & 1) * 0x868;
    slot = (Ov002CardWord *)((char *)&gOv002_Duel + row + 0x30 + idx * 20);
    if (slot->id == 0) {
        return 0;
    }
    /* Keep the byte offset for faceUp to match the indexed load. */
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
