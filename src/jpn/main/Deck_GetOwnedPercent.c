#include "../game/deck.h"

/* Work on a copy because the count removes cards the player lacks. */
int Deck_GetOwnedPercent(const DeckCards *deck) {
    DeckCards copy = *deck;

    return Deck_RemoveMissingCards(&copy);
}
