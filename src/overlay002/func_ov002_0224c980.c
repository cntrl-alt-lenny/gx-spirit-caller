#include "game/ov002_duel.h"

extern unsigned int func_0202b878(int id);
extern void func_ov002_02253458(int player, int kind, int idx);

void func_ov002_0224c980(int a0, int a1, int player)
{
    unsigned int i = 0;
    Ov002CardWord *slot;
    if (data_ov002_022cf16c.players[player & 1].graveCount <= i) return;
    slot = data_ov002_022cf16c.players[player & 1].grave;
    do {
        if (func_0202b878(slot->id) == 0x16)
            func_ov002_02253458(player, 14, i);
        i++;
        slot++;
    } while (i < data_ov002_022cf16c.players[player & 1].graveCount);
}
