#include "game/ov002_duel.h"

struct node;
extern u16 func_ov002_0223de94(struct node *arg0, int arg1);
extern int func_ov002_0223df38(struct node *, int, int *);
extern int func_ov002_0225764c(int arg0, int arg1, int arg2);
extern void func_ov002_0226b204(unsigned int arg);
extern void func_ov002_021d479c(u16 a0, u16 a1, u16 a2, u16 a3);
extern char data_ov002_022ce288[];

extern int data_ov002_022cd3f4[];

int func_ov002_0221cef4(struct node *self) {
    int lo, hi;
    unsigned int packed;
    int player, slot;
    switch (*(int *)(data_ov002_022ce288 + 0x5a8)) {
    case 0x80:
        if (data_ov002_022cf16c.flags & 1) return 0;
        if (!((data_ov002_022cf16c.flags >> 1) & 1)) return 0;
        if (func_ov002_0223df38(self, 0, 0)) {
            packed = func_ov002_0223de94(self, 0);
            lo = packed & 0xff;
            hi = ((u16)packed >> 8) & 0xff;
            if (func_ov002_0225764c((int)self, lo, hi)) {
                player = data_ov002_022cd3f4[0];
                slot = data_ov002_022cd3f4[7];
                if (data_ov002_022cf16c.players[player & 1].slots[slot].card.id) {
                    func_ov002_021d479c((u16)((player ? 0x8000 : 0) | 0x19), (u16)slot, (u16)hi, (u16)lo);
                    return 0x7f;
                }
            }
        }
        return 0;
    case 0x7f:
        func_ov002_0226b204(1);
        return 0;
    default:
        return 0;
    }
}
