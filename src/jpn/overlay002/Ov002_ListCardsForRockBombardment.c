#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern unsigned int Card_GetType(int id);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

void Ov002_ListCardsForRockBombardment(int player, int unused1, int unused2) {
    unsigned int i;

    i = 0;
    if (data_ov002_022cf08c.players[player & 1].deckCount <= i)
        return;
    do {
        if (Card_GetType(data_ov002_022cf08c.players[player & 1].deck[i].id) == 6) {
            Ov002_AddToCardList(player, DECK, i);
        }
        i++;
    } while (i < data_ov002_022cf08c.players[player & 1].deckCount);
}
