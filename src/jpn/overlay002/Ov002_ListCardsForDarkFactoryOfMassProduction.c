#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern int Card_GetFrame(int id);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

void Ov002_ListCardsForDarkFactoryOfMassProduction(int side, int unused1, int unused2)
{
    unsigned int i = 0;

    if (i < data_ov002_022cf08c.players[side & 1].graveCount) {
        do {
            if (Card_GetFrame(data_ov002_022cf08c.players[side & 1].grave[i].id) == 0)
                Ov002_AddToCardList(side, GRAVE, i);
            i++;
        } while (i < data_ov002_022cf08c.players[side & 1].graveCount);
    }
}
