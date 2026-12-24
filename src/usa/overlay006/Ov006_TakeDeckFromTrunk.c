#include "../game/ov006_core.h"

/* Moves the cards of CardStore.deck out of the trunk into the lists. */
int Ov006_TakeDeckFromTrunk(CardStore *store) {
    u32 i;

    for (i = 0; i < store->deck.deckCount; i++) {
        Ov006_MoveCards(store, LIST_DECK, LIST_TRUNK, store->deck.deck[i], 1);
    }
    for (i = 0; i < store->deck.sideCount; i++) {
        Ov006_MoveCards(store, LIST_SIDE, LIST_TRUNK, store->deck.side[i], 1);
    }
    for (i = 0; i < store->deck.fusionCount; i++) {
        Ov006_MoveCards(store, LIST_FUSION, LIST_TRUNK, store->deck.fusion[i], 1);
    }
    return 1;
}
