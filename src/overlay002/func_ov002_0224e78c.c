#include "game/ov002_duel.h"

extern int func_0202e234(int x);
extern int func_ov002_021b9128(int a, int b);
extern int func_ov002_021ca440(int arg0, int arg1);
extern void func_ov002_02253458(int player, int kind, int idx);
void func_ov002_0224e78c(int side)
{
    unsigned int i = 0;
    Ov002CardWord *p;
    int k;
    unsigned int id;
    if (!(i < data_ov002_022cf16c.players[side & 1].handCount)) {
        return;
    }
    k = 11;
    p = data_ov002_022cf16c.players[side & 1].hand;
    do {
        id = p->id;
        if (func_0202e234(id) != 0 && func_ov002_021b9128(id, 3) != 0 && func_ov002_021ca440(side, id) != 0) {
            func_ov002_02253458(side, k, i);
        }
        i++;
        p++;
    } while (i < data_ov002_022cf16c.players[side & 1].handCount);
}
