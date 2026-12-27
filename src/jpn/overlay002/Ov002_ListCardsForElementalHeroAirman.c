#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern int Card_IsElementalOrDestinyHero(int id);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

void Ov002_ListCardsForElementalHeroAirman(int player, int unused1, int unused2) {
    int side = player & 1;
    unsigned int idx = 0;
    unsigned int count = data_ov002_022cf08c.players[side].deckCount;
    if (count > idx) {
        Ov002CardWord *row = data_ov002_022cf08c.players[side].deck;
        Ov002Player *base = &data_ov002_022cf08c.players[side];
        do {
            if (Card_IsElementalOrDestinyHero(row->id)) {
                Ov002_AddToCardList(player, DECK, idx);
            }
            idx++;
            row++;
        } while (idx < base->deckCount);
    }
}
