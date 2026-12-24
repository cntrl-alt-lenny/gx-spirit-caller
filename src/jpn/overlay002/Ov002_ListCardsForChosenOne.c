#include "../game/ov002_duel.h"

extern void Ov002_AddToCardList(int a, int b, int c);

void Ov002_ListCardsForChosenOne(int arg0, int unused1, int unused2)
{
    int i;
    int p = 1 - arg0;

    for (i = 0; i < 3; i++) {
        Ov002_AddToCardList(p, 11, data_ov002_022cf08c.requestValues[i + 1]);
    }
}
