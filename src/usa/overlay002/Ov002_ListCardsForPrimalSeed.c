#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern void Ov002_AddToCardList(u32 player, u32 area, u32 sourceIndex);

void Ov002_ListCardsForPrimalSeed(int aArg, int unused1, int unused2)
{
    u32 a = aArg;
    u32 i = 0;
    u32 idx = a & 1;
    u32 n = data_ov002_022cf08c.players[idx].removedCount;

    if (i < n) {
        do {
            Ov002_AddToCardList(a, REMOVED, i);
            i++;
        } while (i < data_ov002_022cf08c.players[idx].removedCount);
    }
}
