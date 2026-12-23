#include "game/ov002_duel.h"

extern int func_0202effc(int id);
extern int func_ov002_021ca440(int player, int id);
extern void func_ov002_02253458(int player, int kind, int index);

void func_ov002_02250670(int player)
{
    u32 i = 0;
    if (data_ov002_022cf16c.players[player & 1].deckCount <= i)
        return;
    do {
        int id = data_ov002_022cf16c.players[player & 1].deck[i].id;
        if (func_0202effc(id) && func_ov002_021ca440(player, id))
            func_ov002_02253458(player, 13, i);
        i++;
    } while (i < data_ov002_022cf16c.players[player & 1].deckCount);
}
