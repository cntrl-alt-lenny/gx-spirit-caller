#include "../game/ov002_duel.h"

extern void func_ov002_02253370(u32 player, u32 kind, u32 index);

void func_ov002_02248a74(u32 player)
{
    u32 side = player & 1;
    u32 i = 0;
    if (data_ov002_022cf08c.players[side].extraCount > i) {
        do {
            func_ov002_02253370(player, 0xc, i);
            i++;
        } while (i < data_ov002_022cf08c.players[side].extraCount);
    }
}
