#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern int Card_IsGuardian(int card);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);
void Ov002_ListGuardiansInDeck(int player, int unused1, int unused2) {
    int side = player & 1;
    unsigned int idx = 0;
    unsigned int count = gOv002_Duel.players[side].deckCount;
    if (count > idx) {
        Ov002CardWord *row = gOv002_Duel.players[side].deck;
        Ov002Player *base = &gOv002_Duel.players[side];
        do {
            if (Card_IsGuardian(row->id)) {
                Ov002_AddToCardList(player, DECK, idx);
            }
            idx++;
            row++;
        } while (idx < base->deckCount);
    }
}
