#include "../game/ov002_duel.h"

extern int func_0202e1e0(int x);
extern int func_0202e558(int x);
extern int func_ov002_021c3304(int player, int side, int index);
extern void func_ov002_02253370(int player, int kind, int idx);

void func_ov002_0224c1bc(int player)
{
    unsigned int i = 0;
    Ov002CardWord *slot;
    if (data_ov002_022cf08c.players[player & 1].graveCount <= i) return;
    slot = data_ov002_022cf08c.players[player & 1].grave;
    do {
        int id = slot->id;
        if (func_0202e1e0(id) != 0 && func_0202e558(id) != 0 && func_ov002_021c3304(player, player, i) != 0)
            func_ov002_02253370(player, 14, i);
        i++;
        slot++;
    } while (i < data_ov002_022cf08c.players[player & 1].graveCount);
}
