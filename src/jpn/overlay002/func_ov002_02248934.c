#include "../game/ov002_duel.h"

extern int func_0202df24(int a, int b);
extern void func_ov002_02253370(int player, int kind, int idx);
void func_ov002_02248934(int player)
{
    u32 side = player & 1;
    u32 i = 0;
    if (data_ov002_022cf08c.players[side].graveCount > i) {
        Ov002CardWord *row;
        row = data_ov002_022cf08c.players[side].grave;
        do {
            if (func_0202df24(row->id, 0x12e5))
                func_ov002_02253370(player, 14, i);
            i++;
            row++;
        } while (i < data_ov002_022cf08c.players[side].graveCount);
    }
}
