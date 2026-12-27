#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

void Ov002_ListCardsForChosenOne(int arg0, int unused1, int unused2)
{
    int i;
    int p = 1 - arg0;

    for (i = 0; i < 3; i++) {
        Ov002_AddToCardList(p, HAND, data_ov002_022cf08c.requestValues[i + 1]);
    }
}
