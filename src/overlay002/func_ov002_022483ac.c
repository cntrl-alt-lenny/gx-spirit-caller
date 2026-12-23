#include "game/ov002_duel.h"

extern u32 func_0202b878(int id);
extern void func_ov002_02253458(int player, int kind, int idx);

void func_ov002_022483ac(int player)
{
    u32 i = 0;

    if (data_ov002_022cf16c.players[player & 1].graveCount <= i) {
        return;
    }
    do {
        if (func_0202b878(data_ov002_022cf16c.players[player & 1].grave[i].id) == 0x17) {
            func_ov002_02253458(player, 14, i);
        }
        i++;
    } while (i < data_ov002_022cf16c.players[player & 1].graveCount);
}
