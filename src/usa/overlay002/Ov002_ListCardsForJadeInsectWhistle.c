#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern unsigned int Card_GetType(int id);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);
void Ov002_ListCardsForJadeInsectWhistle(int player, int unused1, int unused2) {
    int side = player & 1;
    unsigned int idx = 0;
    unsigned int count = gOv002_Duel.players[side].deckCount;
    if (count > idx) {
        Ov002CardWord *row = gOv002_Duel.players[side].deck;
        Ov002Player *base = &gOv002_Duel.players[side];
        do {
            if (Card_GetType(row->id) == 10) {
                Ov002_AddToCardList(player, DECK, idx);
            }
            idx++;
            row++;
        } while (idx < base->deckCount);
    }
}
