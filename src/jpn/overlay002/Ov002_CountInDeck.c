#include "../game/ov002_field.h"
#include "../game/ov002_card_search.h"

extern int Card_HasSameName(int first, int second);

/* Counts the cards in the player's deck with the same name as cardId. */
int Ov002_CountInDeck(int player, int cardId) {
    int i;
    int count = 0;

    for (i = 0; i < DUEL.players[player & 1].deckCount; i++) {
        if (Card_HasSameName(DUEL.players[player & 1].deck[i].id, cardId) != 0) {
            count++;
        }
    }
    return count;
}
