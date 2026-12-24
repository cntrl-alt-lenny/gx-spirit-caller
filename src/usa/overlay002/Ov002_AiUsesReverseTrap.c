#include "../game/ov002_duel.h"

typedef struct {
    u16 pad;
    u16 side : 1;
    u16 idx : 5;
} Ent;

extern int func_ov002_02280870(int side);

int Ov002_AiUsesReverseTrap(Ent *p)
{
    int r;
    int ret;

    if (p->idx >= 10) {
        return 0;
    }
    if (func_ov002_02280870(p->side) > 0) {
        return 0;
    }
    data_ov002_022cf08c.players[p->side & 1].slots[p->idx].active = 1;
    r = func_ov002_02280870(p->side);
    data_ov002_022cf08c.players[p->side & 1].slots[p->idx].active = 0;
    ret = 0;
    if (r > 0) {
        ret = 1;
    }
    return ret;
}
