#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern unsigned int Card_GetType(int id);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

void Ov002_ListCardsForDarkSage(int player, int unused1, int unused2) {
    unsigned idx = 0;
    if (data_ov002_022cf08c.players[player & 1].deckCount > idx) {
        Ov002CardWord *row = data_ov002_022cf08c.players[player & 1].deck;
        Ov002Player *p = &data_ov002_022cf08c.players[player & 1];
        do {
            if (Card_GetType(row->id) == 0x16) {
                Ov002_AddToCardList(player, DECK, idx);
            }
            idx++;
            row++;
        } while (idx < p->deckCount);
    }
}
