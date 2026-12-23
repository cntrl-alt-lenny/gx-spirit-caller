#include "../game/ov002_duel.h"

extern int func_0202e1e0(int x);
extern int func_0202de48(int x);
extern int func_0202b854(int x);
extern void func_ov002_02253370(int player, int kind, int idx);

void func_ov002_0224dff4(int side)
{
    unsigned int i = 0;

    if (i < data_ov002_022cf08c.players[side & 1].deckCount) {
        do {
            int id = data_ov002_022cf08c.players[side & 1].deck[i].id;
            if (func_0202e1e0(id) != 0 && func_0202de48(id) == 0 && func_0202b854(id) <= 3)
                func_ov002_02253370(side, 13, i);
            i++;
        } while (i < data_ov002_022cf08c.players[side & 1].deckCount);
    }
}
