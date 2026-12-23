#include "game/ov002_duel.h"

extern int func_0202e234(int x);
extern int func_0202b8a8(int id);
extern unsigned int func_0202b878(int id);
extern void func_ov002_02253458(int player, int a, int b);

void func_ov002_0224b0b0(int player)
{
    unsigned int i;

    i = 0;
    if (data_ov002_022cf16c.players[player & 1].deckCount > i) {
        do {
            int id = data_ov002_022cf16c.players[player & 1].deck[i].id;
            if (func_0202e234(id) && func_0202b8a8(id) <= 4 && func_0202b878(id) == 0xf)
                func_ov002_02253458(player, 0xd, i);
            i++;
        } while (i < data_ov002_022cf16c.players[player & 1].deckCount);
    }
}
