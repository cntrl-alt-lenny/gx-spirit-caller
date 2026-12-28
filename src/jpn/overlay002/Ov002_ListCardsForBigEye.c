#include "../game/ov002_field.h"

extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

/* Lists the top five cards of the Deck, or all of a smaller Deck. */
void Ov002_ListCardsForBigEye(int player, int unusedCard, int unusedFilter) {
    int i;

    for (i = 0; i < DUEL.players[player & 1].deckCount && i < 5; i++) {
        Ov002_AddToCardList(player, DECK, i);
    }
}
