#include "../game/ov002_duel.h"

extern int func_0202e1e0(int x);
extern unsigned int func_0202b854(int id);
extern int func_0202de48(int unused0);
extern int func_ov002_021ca360(int arg0, int arg1);
extern void func_ov002_02253370(int player, int kind, int idx);
void func_ov002_0224e1d0(int side)
{
    unsigned int i = 0;
    Ov002CardWord *p;
    int k;
    unsigned int id;
    if (!(i < data_ov002_022cf08c.players[side & 1].deckCount)) {
        return;
    }
    k = 13;
    p = data_ov002_022cf08c.players[side & 1].deck;
    do {
        id = p->id;
        if (func_0202e1e0(id) != 0 && (int)func_0202b854(id) <= 2 && func_0202de48(id) == 0) {
            if (func_ov002_021ca360(side, id) != 0) {
                func_ov002_02253370(side, k, i);
            }
        }
        i++;
        p++;
    } while (i < data_ov002_022cf08c.players[side & 1].deckCount);
}
