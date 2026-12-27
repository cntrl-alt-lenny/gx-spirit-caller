#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

void Ov002_ListCardsForEntireDeckAndGrave(int player, int unused1, int unused2) {
    unsigned int i;

    i = 0;
    if (data_ov002_022cf08c.players[player & 1].deckCount > i) {
        do {
            Ov002_AddToCardList(player, DECK, i);
            i++;
        } while (i < data_ov002_022cf08c.players[player & 1].deckCount);
    }
    i = 0;
    if (data_ov002_022cf08c.players[player & 1].graveCount > i) {
        do {
            Ov002_AddToCardList(player, GRAVE, i);
            i++;
        } while (i < data_ov002_022cf08c.players[player & 1].graveCount);
    }
}
