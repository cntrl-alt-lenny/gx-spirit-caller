#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern void Ov002_AddToCardList(u32 player, u32 area, u32 sourceIndex);

void func_ov002_0224f7c4(int argArg, int unused1, int unused2)
{
    u32 arg = argArg;
    u32 idx = arg & 1;
    u32 i = 0;

    if (i < data_ov002_022cf08c.players[idx].graveCount) {
        do {
            Ov002_AddToCardList(arg, GRAVE, i);
            i++;
        } while (i < data_ov002_022cf08c.players[idx].graveCount);
    }
}
