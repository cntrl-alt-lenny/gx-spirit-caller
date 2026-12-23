#include "game/ov002_duel.h"

typedef struct {
    u16 a;
    u16 side : 1;
    u16 idx : 5;
    u16 rest : 10;
} Arg;

extern int func_ov002_021b3ecc(u32 side, u32 idx, u32 a);

int func_ov002_02204db8(Arg *p)
{
    if (data_ov002_022cf16c.turnPlayer != p->side) {
        return data_ov002_022cf16c.players[p->side & 1].handCount < 4;
    }
    return func_ov002_021b3ecc(p->side, p->idx, p->a);
}
