#include "game/ov002_duel.h"

extern int func_0202e234(int x);
extern int func_0202b950(int unused0);
extern unsigned int func_0202b878(int id);
extern int func_ov002_021ca440(int arg0, int arg1);
extern void func_ov002_02253458(int player, int kind, int idx);
void func_ov002_0224e840(int side)
{
    unsigned int i = 0;
    Ov002CardWord *p;
    int k;
    unsigned int id;
    if (!(i < data_ov002_022cf16c.players[side & 1].deckCount)) {
        return;
    }
    k = 13;
    p = data_ov002_022cf16c.players[side & 1].deck;
    do {
        id = p->id;
        if (func_0202e234(id) != 0 && func_0202b950(id) <= 2000 && func_0202b878(id) == 18) {
            if (func_ov002_021ca440(side, id) != 0) {
                func_ov002_02253458(side, k, i);
            }
        }
        i++;
        p++;
    } while (i < data_ov002_022cf16c.players[side & 1].deckCount);
}
