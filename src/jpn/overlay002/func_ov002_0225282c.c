#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern int Card_IsInSet1A90(int card);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);
void Ov002_ListCardsForCard6807(int player, int unused1, int unused2) {
    int b0 = player & 1;
    unsigned int idx = 0;
    unsigned int cnt = gOv002_Duel.players[b0].deckCount;
    if (cnt > idx) {
        Ov002CardWord *row = gOv002_Duel.players[b0].deck;
        Ov002Player *base = &gOv002_Duel.players[b0];
        do {
            if (Card_IsInSet1A90(row->id) != 0) {
                Ov002_AddToCardList(player, DECK, idx);
            }
            idx++;
            row++;
        } while (idx < base->deckCount);
    }
}
