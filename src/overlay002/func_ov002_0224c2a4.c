#include "game/ov002_duel.h"

extern int func_0202e234(int x);
extern int func_0202e5ac(int x);
extern int func_ov002_021c33e4(int player, int side, int index);
extern void func_ov002_02253458(int player, int kind, int idx);

void func_ov002_0224c2a4(int player)
{
    unsigned int i = 0;
    Ov002CardWord *slot;
    if (data_ov002_022cf16c.players[player & 1].graveCount <= i) return;
    slot = data_ov002_022cf16c.players[player & 1].grave;
    do {
        int id = slot->id;
        if (func_0202e234(id) != 0 && func_0202e5ac(id) != 0 && func_ov002_021c33e4(player, player, i) != 0)
            func_ov002_02253458(player, 14, i);
        i++;
        slot++;
    } while (i < data_ov002_022cf16c.players[player & 1].graveCount);
}
