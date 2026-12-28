#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

void Ov002_ListAllCardsInGrave(int argArg, int unused1, int unused2)
{
    u32 arg = argArg;
    u32 idx = arg & 1;
    u32 i = 0;

    if (i < gOv002_Duel.players[idx].graveCount) {
        do {
            Ov002_AddToCardList(arg, GRAVE, i);
            i++;
        } while (i < gOv002_Duel.players[idx].graveCount);
    }
}
