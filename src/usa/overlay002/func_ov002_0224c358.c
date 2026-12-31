#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"
#include "../game/card_text.h"
#include "../game/ov002_list_actions.h"

extern unsigned int Card_GetType(int id);
extern int Card_GetDefenceOrUnknown(int id);

void Ov002_ListCardsForDeckZombiesUpTo1200Def(int player, int unused1, int unused2)
{
    unsigned int i = 0;
    Ov002CardWord *slot;
    if (gOv002_Duel.players[player & 1].deckCount <= i) {
        return;
    }
    slot = gOv002_Duel.players[player & 1].deck;
    do {
        int id = slot->id;
        if (Card_IsMonster(id) != 0 && Card_GetDefenceOrUnknown(id) <= 0x4b0 &&
            Card_GetType(id) == 2) {
            Ov002_AddToCardList(player, DECK, i);
        }
        i++;
        slot++;
    } while (i < gOv002_Duel.players[player & 1].deckCount);
}
