#include "../game/ov002_duel.h"

extern void func_ov002_02253370(u32 a, u32 b, u32 c);

void func_ov002_0224d3c4(u32 a)
{
    u32 i = 0;
    u32 idx = a & 1;
    u32 n = data_ov002_022cf08c.players[idx].removedCount;

    if (i < n) {
        do {
            func_ov002_02253370(a, 0xf, i);
            i++;
        } while (i < data_ov002_022cf08c.players[idx].removedCount);
    }
}
