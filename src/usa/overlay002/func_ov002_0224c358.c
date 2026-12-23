#include "../game/ov002_duel.h"

extern unsigned int func_0202b824(int id);
extern int func_0202b92c(int unused0);
extern int func_0202e1e0(int x);
extern void func_ov002_02253370(int player, int kind, int idx);

void func_ov002_0224c358(int player)
{
    unsigned int i = 0;
    Ov002CardWord *slot;
    if (data_ov002_022cf08c.players[player & 1].deckCount <= i) return;
    slot = data_ov002_022cf08c.players[player & 1].deck;
    do {
        int id = slot->id;
        if (func_0202e1e0(id) != 0 && func_0202b92c(id) <= 0x4b0 && func_0202b824(id) == 2)
            func_ov002_02253370(player, 13, i);
        i++;
        slot++;
    } while (i < data_ov002_022cf08c.players[player & 1].deckCount);
}
