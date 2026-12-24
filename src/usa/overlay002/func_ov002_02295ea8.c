#include "../game/ov002_duel.h"

typedef struct {
    u16 a;
    u16 side : 1;
    u16 idx : 5;
    u16 mid : 6;
    u16 state : 2;
    u16 rest : 2;
} Obj;

extern int Ov002_CountFittingSlotsOf(Obj *o, int v);

int func_ov002_02295ea8(Obj *o)
{
    int r;
    u32 s = o->side & 1;
    u32 i = o->idx;
    if (data_ov002_022cf08c.players[s].slots[i].flags >> 21 & 1) {
        return 0;
    }
    o->state = 1;
    r = Ov002_CountFittingSlotsOf(o, 1 - o->side);
    o->state = 3;
    return r != 0;
}
