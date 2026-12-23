#include "game/ov002_duel.h"

extern unsigned int func_0202b8a8(int id);
extern int func_0202e234(int x);
extern int func_ov002_021ca440(int arg0, int arg1);
extern int func_ov002_021b3fd8(int arg0, int arg1, int arg2, int arg3);
extern void func_ov002_02253458(int player, int kind, int idx);

void func_ov002_0224c358(int player)
{
    unsigned int i = 0;
    int id;
    Ov002CardWord *slot;
    if (data_ov002_022cf16c.players[player & 1].deckCount <= i) return;
    slot = data_ov002_022cf16c.players[player & 1].deck;
    do {
        id = slot->id;
        if (func_0202e234(id) != 0 && func_0202b8a8(id) == 4 && func_ov002_021ca440(player, id) != 0 && func_ov002_021b3fd8(player, 11, 0x12a1, slot->index * 2 + slot->player) == 0)
            func_ov002_02253458(player, 13, i);
        i++;
        slot++;
    } while (i < data_ov002_022cf16c.players[player & 1].deckCount);
}
