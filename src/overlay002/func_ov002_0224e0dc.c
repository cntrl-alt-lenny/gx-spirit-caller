#include "game/ov002_duel.h"

extern int func_0202e234(int x);
extern int func_0202de9c(int x);
extern int func_0202b8a8(int x);
extern void func_ov002_02253458(int player, int kind, int idx);

void func_ov002_0224e0dc(int side)
{
    unsigned int i = 0;

    if (i < data_ov002_022cf16c.players[side & 1].deckCount) {
        do {
            int id = data_ov002_022cf16c.players[side & 1].deck[i].id;
            if (func_0202e234(id) != 0 && func_0202de9c(id) == 0 && func_0202b8a8(id) <= 3)
                func_ov002_02253458(side, 13, i);
            i++;
        } while (i < data_ov002_022cf16c.players[side & 1].deckCount);
    }
}
