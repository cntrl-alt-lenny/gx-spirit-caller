#include "game/ov002_duel.h"

extern int func_0202df78(int a, int b);
extern void func_ov002_02253458(int player, int kind, int idx);
void func_ov002_02248a1c(int player)
{
    u32 side = player & 1;
    u32 i = 0;
    if (data_ov002_022cf16c.players[side].graveCount > i) {
        Ov002CardWord *row;
        row = data_ov002_022cf16c.players[side].grave;
        do {
            if (func_0202df78(row->id, 0x12e5))
                func_ov002_02253458(player, 14, i);
            i++;
            row++;
        } while (i < data_ov002_022cf16c.players[side].graveCount);
    }
}
