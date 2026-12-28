#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetIcon(int id);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

void Ov002_ListCardsForGraveContinuousSpells(int side, int unused1, int unused2)
{
    unsigned int i = 0;

    if (i < gOv002_Duel.players[side & 1].graveCount) {
        do {
            if (Card_GetType(gOv002_Duel.players[side & 1].grave[i].id) == 0x16 &&
                Card_GetIcon(gOv002_Duel.players[side & 1].grave[i].id) == 4)
                Ov002_AddToCardList(side, GRAVE, i);
            i++;
        } while (i < gOv002_Duel.players[side & 1].graveCount);
    }
}
