#include "ov002_core.h"

extern int Card_IsFusion(int id);
extern int Ov002_MoveSlotsByEffect(int self, int mask, int kind, int flags);

int func_ov002_021de438(int self, int player, int idx) {
    struct Ov002Slot *slot = (struct Ov002Slot *)((char *)data_ov002_022cf08c
        + (player & 1) * 0x868 + idx * 0x14 + 0x30);
    int id = slot->id;
    int mask = 1 << (idx + player * 16);
    int cmd = (Card_IsFusion(id) != 0) ? 0xc : 0xd;
    return Ov002_MoveSlotsByEffect(self, mask, cmd, 2) != 0;
}
