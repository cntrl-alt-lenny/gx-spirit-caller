#include "../game/ov002_effect.h"

/* targets[0] and targets[1] of the effect keep the die of each player. */
extern struct { char pad0[0x5a8]; int state; u32 count; } gOv002_Chain;
extern struct { char pad0[0xcec]; u32 side; } data_ov002_022d008c;
extern struct { char pad0[0xb0]; u16 val; } gOv002_DuelRequestAndReply;

extern void Ov002_RequestDieRoll(int player, int slot);
extern int Ov002_DealEffectDamage(Ov002Effect *effect, int side, int amount);

int Ov002_ResolveDiceDuelDamage(Ov002Effect *p)
{
    int state = gOv002_Chain.state;
    u32 side = data_ov002_022d008c.side ^ gOv002_Chain.count;

    switch (state) {
    case 0x80:
        gOv002_Chain.count = 0;
        return 0x7f;
    case 0x7f: {
        int r;
        if (side == p->player) {
            r = p->slot;
        } else {
            r = -1;
        }
        Ov002_RequestDieRoll(side, r);
        return 0x7e;
    }
    case 0x7e: {
        int idx;
        int t;
        int n;
        p->targets[side] = gOv002_DuelRequestAndReply.val;
        n = ++gOv002_Chain.count;
        if (n < 2) {
            return 0x7f;
        }
        if (p->targets[0] == p->targets[1]) {
            return 0x80;
        }
        idx = (p->targets[0] > p->targets[1]);
        t = p->targets[1 - idx];
        Ov002_DealEffectDamage(p, idx, t == 6 ? 0x1770 : t * 500);
        return 0;
    }
    }
    return 0;
}
