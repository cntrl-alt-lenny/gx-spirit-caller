#include "../game/ov002_duel.h"

struct node;
extern u16 Ov002_GetTargetSlot(struct node *arg0, int arg1);
extern int Ov002_IsTargetStillThere(struct node *, int, int *);
extern int func_ov002_02257564(int arg0, int arg1, int arg2);
extern void func_ov002_0226b114(unsigned int arg);
extern void Ov002_QueueCommand(u16 a0, u16 a1, u16 a2, u16 a3);
extern char data_ov002_022ce1a8[];

extern int gOv002_Battle[];

int func_ov002_0221ce04(struct node *self) {
    int lo, hi;
    unsigned int packed;
    int player, slot;
    switch (*(int *)(data_ov002_022ce1a8 + 0x5a8)) {
    case 0x80:
        if (data_ov002_022cf08c.flags & 1) return 0;
        if (!((data_ov002_022cf08c.flags >> 1) & 1)) return 0;
        if (Ov002_IsTargetStillThere(self, 0, 0)) {
            packed = Ov002_GetTargetSlot(self, 0);
            lo = packed & 0xff;
            hi = ((u16)packed >> 8) & 0xff;
            if (func_ov002_02257564((int)self, lo, hi)) {
                player = gOv002_Battle[0];
                slot = gOv002_Battle[7];
                if (data_ov002_022cf08c.players[player & 1].slots[slot].card.id) {
                    Ov002_QueueCommand((u16)((player ? 0x8000 : 0) | 0x19), (u16)slot, (u16)hi, (u16)lo);
                    return 0x7f;
                }
            }
        }
        return 0;
    case 0x7f:
        func_ov002_0226b114(1);
        return 0;
    default:
        return 0;
    }
}
