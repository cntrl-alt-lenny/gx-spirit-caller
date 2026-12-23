#include "../game/ov002_duel.h"

extern unsigned int func_0202b854(int id);
extern int func_0202e1e0(int x);
extern int func_ov002_021ca360(int arg0, int arg1);
extern int func_ov002_021b3ef8(int arg0, int arg1, int arg2, int arg3);
extern void func_ov002_02253370(int player, int kind, int idx);

void func_ov002_0224c270(int player)
{
    unsigned int i = 0;
    int id;
    Ov002CardWord *slot;
    if (data_ov002_022cf08c.players[player & 1].deckCount <= i) return;
    slot = data_ov002_022cf08c.players[player & 1].deck;
    do {
        id = slot->id;
        if (func_0202e1e0(id) != 0 && func_0202b854(id) == 4 && func_ov002_021ca360(player, id) != 0 && func_ov002_021b3ef8(player, 11, 0x12a1, slot->index * 2 + slot->player) == 0)
            func_ov002_02253370(player, 13, i);
        i++;
        slot++;
    } while (i < data_ov002_022cf08c.players[player & 1].deckCount);
}
