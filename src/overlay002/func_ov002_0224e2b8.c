#include "game/ov002_duel.h"

extern int func_0202e234(int x);
extern unsigned int func_0202b8a8(int id);
extern int func_0202de9c(int unused0);
extern int func_ov002_021ca440(int arg0, int arg1);
extern void func_ov002_02253458(int player, int kind, int idx);
void func_ov002_0224e2b8(int side)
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
        if (func_0202e234(id) != 0 && (int)func_0202b8a8(id) <= 2 && func_0202de9c(id) == 0) {
            if (func_ov002_021ca440(side, id) != 0) {
                func_ov002_02253458(side, k, i);
            }
        }
        i++;
        p++;
    } while (i < data_ov002_022cf16c.players[side & 1].deckCount);
}
