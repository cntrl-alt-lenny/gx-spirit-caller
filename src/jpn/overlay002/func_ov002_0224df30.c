#include "../game/ov002_duel.h"

extern int func_0202e1e0(int x);
extern int func_0202de48(int x);
extern int func_0202b854(int x);
extern int func_ov002_021c3304(int a, int b, int c);
extern void func_ov002_02253370(int a, int b, int c);

void func_ov002_0224df30(int side)
{
    unsigned int i = 0;
    Ov002CardWord *p;
    int k;
    unsigned int id;

    if (!(i < (unsigned int)data_ov002_022cf08c.players[side & 1].graveCount)) {
        return;
    }
    k = 14;
    p = data_ov002_022cf08c.players[side & 1].grave;
    do {
        id = p->id;
        if (func_0202e1e0(id) != 0 && func_0202de48(id) == 0 && func_0202b854(id) <= 3) {
            if (func_ov002_021c3304(side, side, i) != 0) {
                func_ov002_02253370(side, k, i);
            }
        }
        i++;
        p++;
    } while (i < data_ov002_022cf08c.players[side & 1].graveCount);
}
