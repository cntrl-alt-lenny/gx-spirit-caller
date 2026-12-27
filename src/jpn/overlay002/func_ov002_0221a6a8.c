#include "../game/ov002_duel.h"

struct Arg {
    u16 id;
    u16 side : 1;
    u16 rest : 15;
    u16 rest2 : 6;
    u16 val : 9;
    u16 pad : 1;
};

extern void Ov002_AddPlayerEffect(u32 player, u32 b, u16 c, u32 d);

int func_ov002_0221a6a8(struct Arg *p, int unused1)
{
    u32 h = p->id;
    u32 v;    /* not set for any other id */

    switch (h) {
    case 0x137e:
        if (p->side == data_ov002_022cf08c.turnPlayer) {
            v = (data_ov002_022cf08c.phase >= 1) << 1;
        } else {
            v = 1;
        }
        break;
    case 0x14fd:
        v = (p->side == data_ov002_022cf08c.turnPlayer) + 1;
        break;
    }
    {
        unsigned char t = v & 0xf;
        Ov002_AddPlayerEffect(p->side, h, (t << 4) | 1, p->val);
    }
    return 0;
}
