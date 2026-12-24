#include "../game/ov002_duel.h"

extern void Ov002_AddToCardList(u32 a, u32 b, u32 c);

void func_ov002_0224f7c4(int argArg, int unused1, int unused2)
{
    u32 arg = argArg;
    u32 idx = arg & 1;
    u32 i = 0;

    if (i < data_ov002_022cf08c.players[idx].graveCount) {
        do {
            Ov002_AddToCardList(arg, 0xe, i);
            i++;
        } while (i < data_ov002_022cf08c.players[idx].graveCount);
    }
}
