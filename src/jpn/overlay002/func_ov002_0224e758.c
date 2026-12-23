#include "../game/ov002_duel.h"

extern int func_0202e1e0(int x);
extern int func_0202b8fc(int unused0);
extern unsigned int func_0202b824(int id);
extern int func_ov002_021ca360(int arg0, int arg1);
extern void func_ov002_02253370(int player, int kind, int idx);
void func_ov002_0224e758(int side)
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
        if (func_0202e1e0(id) != 0 && func_0202b8fc(id) <= 2000 && func_0202b824(id) == 18) {
            if (func_ov002_021ca360(side, id) != 0) {
                func_ov002_02253370(side, k, i);
            }
        }
        i++;
        p++;
    } while (i < data_ov002_022cf08c.players[side & 1].deckCount);
}
