#include "../game/ov002_duel.h"

extern unsigned int func_0202b824(int id);
extern void func_ov002_02253370(int player, int kind, int idx);

void func_ov002_0224bf4c(int player)
{
    unsigned int i = 0;
    if (data_ov002_022cf08c.players[player & 1].deckCount <= i) return;
    do {
        if (func_0202b824(data_ov002_022cf08c.players[player & 1].deck[i].id) == 0x17)
            func_ov002_02253370(player, 13, i);
        i++;
    } while (i < data_ov002_022cf08c.players[player & 1].deckCount);
}
