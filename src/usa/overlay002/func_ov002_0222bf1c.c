#include "../game/ov002_duel.h"

struct Arg {
    u16 id;
    u16 player : 1;
    u16 idx : 5;
    u16 _p : 10;
    u16 _q : 6;
    u16 val : 9;
    u16 _r : 1;
};

extern int data_ov002_022ce1a8[];

extern void Ov002_QueueAddSlotEffect(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern void func_ov002_0226b168(int player, int slot);

int func_ov002_0222bf1c(struct Arg *arg)
{
    Ov002Slot *s;
    int p = arg->player;
    int idx = arg->idx;

    s = &data_ov002_022cf08c.players[p & 1].slots[idx];

    if (arg->val != s->card.index * 2 + s->card.player) {
        return 0;
    }
    if (data_ov002_022cf08c.players[p & 1].slots[idx].active == 0) {
        return 0;
    }
    switch (data_ov002_022ce1a8[0x5a8 / 4]) {
    case 0x80:
        func_ov002_0226b168(p, idx);
        return 0x7f;
    case 0x7f:
        Ov002_QueueAddSlotEffect(p, idx, arg->id, 3, (u16)(data_ov002_022cf08c.replyValues[0] * 200));
        return 0;
    default:
        return 0;
    }
}
