#include "../game/ov002_duel.h"

extern int func_0202e1e0(int x);
extern int func_0202b854(int id);
extern unsigned int func_0202b824(int id);
extern void func_ov002_02253370(int player, int a, int b);

void func_ov002_0224afc8(int player)
{
    unsigned int i;

    i = 0;
    if (data_ov002_022cf08c.players[player & 1].deckCount > i) {
        do {
            int id = data_ov002_022cf08c.players[player & 1].deck[i].id;
            if (func_0202e1e0(id) && func_0202b854(id) <= 4 && func_0202b824(id) == 0xf)
                func_ov002_02253370(player, 0xd, i);
            i++;
        } while (i < data_ov002_022cf08c.players[player & 1].deckCount);
    }
}
