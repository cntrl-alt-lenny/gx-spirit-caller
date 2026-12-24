#include "../game/ov002_duel.h"

struct Node;

extern int Ov002_IsTargetStillThere(struct Node *self, int idx, int *out);
extern int func_ov002_02257564(int arg0, int arg1, int arg2);
extern void Ov002_QueueFlipCardDisplay(int arg0, int arg1, int arg2);
extern void Ov002_QueueSendCardId(int arg0, int arg1);
extern void Ov002_QueueWait(int arg0);
int func_ov002_02212bf8(struct Node *self) {
    int local;
    if (Ov002_IsTargetStillThere(self, 0, &local)) {
        int hi = (int)(unsigned short)local >> 8;
        int side = local & 0xff;
        int slot = hi & 0xff;
        if (func_ov002_02257564((int)self, side, slot)) {
            Ov002_QueueFlipCardDisplay(side, slot, 1);
            Ov002_QueueSendCardId(side, data_ov002_022cf08c.players[side & 1].slots[slot].card.id);
            Ov002_QueueWait(30);
            Ov002_QueueFlipCardDisplay(side, slot, 0);
        }
    }
    return 0;
}
