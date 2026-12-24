#include "../game/ov006_core.h"

/* Adds the cards of CardStore.deck to the trunk, as new copies. */
int Ov006_AddDeckToTrunk(CardStore *store) {
    u32 i;

    for (i = 0; i < store->deck.deckCount; i++) {
        Ov006_MoveCards(store, LIST_TRUNK, NO_LIST, store->deck.deck[i], 1);
    }
    for (i = 0; i < store->deck.sideCount; i++) {
        Ov006_MoveCards(store, LIST_TRUNK, NO_LIST, store->deck.side[i], 1);
    }
    for (i = 0; i < store->deck.fusionCount; i++) {
        Ov006_MoveCards(store, LIST_TRUNK, NO_LIST, store->deck.fusion[i], 1);
    }
    return 1;
}
