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

extern int gOv002_Chain[];

extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effectKey,
        int kindAndParameter,
        unsigned short value);
extern void Ov002_RequestDieRoll(int player, int slot);

int Ov002_ResolveApplyDieRollTimes200(struct Arg *arg)
{
    Ov002Slot *s;
    int p = arg->player;
    int idx = arg->idx;

    s = &gOv002_Duel.players[p & 1].slots[idx];

    if (arg->val != s->card.index * 2 + s->card.player) {
        return 0;
    }
    if (gOv002_Duel.players[p & 1].slots[idx].active == 0) {
        return 0;
    }
    switch (gOv002_Chain[0x5a8 / 4]) {
    case 0x80:
        Ov002_RequestDieRoll(p, idx);
        return 0x7f;
    case 0x7f:
        Ov002_QueueAddSlotEffect(p, idx, arg->id, 3, (u16)(gOv002_Duel.replyValues[0] * 200));
        return 0;
    default:
        return 0;
    }
}
