#include "../game/ov002_duel.h"

extern void func_ov002_02253370(u32 a, u32 b, u32 c);

void func_ov002_0224f7c4(u32 arg)
{
    u32 idx = arg & 1;
    u32 i = 0;

    if (i < data_ov002_022cf08c.players[idx].graveCount) {
        do {
            func_ov002_02253370(arg, 0xe, i);
            i++;
        } while (i < data_ov002_022cf08c.players[idx].graveCount);
    }
}
