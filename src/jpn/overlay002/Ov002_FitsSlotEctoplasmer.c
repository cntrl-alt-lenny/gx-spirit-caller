#include "ov002_core.h"
extern char gOv002_Duel_SlotActive[];
extern int Ov002_CanTribute(int tributingPlayer, int player, int slot);

struct Ov002Effect;
int Ov002_FitsSlotEctoplasmer(struct Ov002Effect *unusedEffect, int side, int idx) {
    if (Ov002_CanTribute(D016C->f_cec, side, idx) == 0) return 0;
    char *row = gOv002_Duel_SlotActive + (side & 1) * 0x868;
    return *(unsigned short *)(row + idx * 0x14) != 0;
}
