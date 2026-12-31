#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"
#include "../game/card_data.h"
#include "../game/card_text.h"
#include "../game/ov002_list_actions.h"

extern unsigned int Card_GetLevel(int id);

void Ov002_ListCardsForDeckNormalsUpToLevelThree(int side, int unused1, int unused2)
{
    unsigned int i = 0;

    if (i < gOv002_Duel.players[side & 1].deckCount) {
        do {
            int id = gOv002_Duel.players[side & 1].deck[i].id;
            if (Card_IsMonster(id) != 0 && Card_GetFrame(id) == 0 && (int)Card_GetLevel(id) <= 3) {
                Ov002_AddToCardList(side, DECK, i);
            }
            i++;
        } while (i < gOv002_Duel.players[side & 1].deckCount);
    }
}
