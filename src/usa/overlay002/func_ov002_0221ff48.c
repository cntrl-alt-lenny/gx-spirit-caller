#include "../game/ov002_duel.h"

typedef struct {
    u16 f0;
    u16 side:1;
    u16 idx:5;
    u16 pad2:10;
    u16 pad3:6;
    u16 val:9;
    u16 pad4:1;
    u16 f6, f8, fa, fc;
} S;

extern void Ov002_QueueAddSlotEffect(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
int func_ov002_0221ff48(S *p, int unused1) {
    u16 side = p->side;
    u16 idx = p->idx;
    u16 val = p->val;

    if (data_ov002_022cf08c.players[side & 1].slots[idx].card.index * 2 + data_ov002_022cf08c.players[side & 1].slots[idx].card.player != val) return 0;
    if (data_ov002_022cf08c.players[side & 1].slots[idx].active != 0) {
        int amount = 0;
        if (p->f0 == 0x1835) amount = p->fc * 1000;
        Ov002_QueueAddSlotEffect(side, idx, p->f0, 3, (u16)amount);
    }
    return 0;
}
