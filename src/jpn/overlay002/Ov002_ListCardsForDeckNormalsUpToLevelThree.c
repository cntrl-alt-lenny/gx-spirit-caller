#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern int Card_IsMonster(int id);
extern int Card_GetFrame(int id);
extern int Card_GetLevel(int id);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

void Ov002_ListCardsForDeckNormalsUpToLevelThree(int side, int unused1, int unused2)
{
    unsigned int i = 0;

    if (i < data_ov002_022cf08c.players[side & 1].deckCount) {
        do {
            int id = data_ov002_022cf08c.players[side & 1].deck[i].id;
            if (Card_IsMonster(id) != 0 && Card_GetFrame(id) == 0 && Card_GetLevel(id) <= 3)
                Ov002_AddToCardList(side, DECK, i);
            i++;
        } while (i < data_ov002_022cf08c.players[side & 1].deckCount);
    }
}
