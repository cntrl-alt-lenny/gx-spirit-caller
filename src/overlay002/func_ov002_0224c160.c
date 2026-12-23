#include "game/ov002_duel.h"

extern unsigned int func_0202b8c0(int id);
extern void func_ov002_02253458(int player, int kind, int idx);

void func_ov002_0224c160(int player)
{
    unsigned int i = 0;
    Ov002CardWord *slot;
    if (data_ov002_022cf16c.players[player & 1].deckCount <= i) return;
    slot = data_ov002_022cf16c.players[player & 1].deck;
    do {
        if (func_0202b8c0(slot->id) == 2)
            func_ov002_02253458(player, 13, i);
        i++;
        slot++;
    } while (i < data_ov002_022cf16c.players[player & 1].deckCount);
}
