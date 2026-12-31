#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_list.h"
#include "../game/ov002_list_actions.h"

void Ov002_ListCardsForExactIdInHandOrDeck(int player, int unused, int card) {
    unsigned idx = 0;
    if (gOv002_Duel.players[player & 1].handCount > idx) {
        Ov002CardWord *row = gOv002_Duel.players[player & 1].hand;
        Ov002Player *base = &gOv002_Duel.players[player & 1];
        do {
            if (card == row->id) {
                Ov002_AddToCardList(player, HAND, idx);
            }
            idx++;
            row++;
        } while (idx < base->handCount);
    }
    idx = 0;
    if (gOv002_Duel.players[player & 1].deckCount > idx) {
        Ov002CardWord *row = gOv002_Duel.players[player & 1].deck;
        Ov002Player *base = &gOv002_Duel.players[player & 1];
        do {
            if (card == row->id) {
                Ov002_AddToCardList(player, DECK, idx);
            }
            idx++;
            row++;
        } while (idx < base->deckCount);
    }
}
