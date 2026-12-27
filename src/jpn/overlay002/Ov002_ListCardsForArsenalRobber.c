#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern u32 Card_GetIcon(int id);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

void Ov002_ListCardsForArsenalRobber(int player, int unused1, int unused2)
{
    u32 i = 0;
    Ov002CardWord *card;

    if (i >= data_ov002_022cf08c.players[player & 1].deckCount) {
        return;
    }
    card = data_ov002_022cf08c.players[player & 1].deck;
    do {
        if (Card_GetIcon(card->id) == 3) {
            Ov002_AddToCardList(player, DECK, i);
        }
        i++;
        card++;
    } while (i < data_ov002_022cf08c.players[player & 1].deckCount);
}
