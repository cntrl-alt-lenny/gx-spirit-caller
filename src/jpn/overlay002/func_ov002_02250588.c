#include "../game/ov002_duel.h"

extern int func_0202efa8(int id);
extern int func_ov002_021ca360(int player, int id);
extern void func_ov002_02253370(int player, int kind, int index);

void func_ov002_02250588(int player)
{
    u32 i = 0;
    if (data_ov002_022cf08c.players[player & 1].deckCount <= i)
        return;
    do {
        int id = data_ov002_022cf08c.players[player & 1].deck[i].id;
        if (func_0202efa8(id) && func_ov002_021ca360(player, id))
            func_ov002_02253370(player, 13, i);
        i++;
    } while (i < data_ov002_022cf08c.players[player & 1].deckCount);
}
