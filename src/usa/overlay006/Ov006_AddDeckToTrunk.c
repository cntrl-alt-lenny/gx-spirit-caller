#include "../game/ov006_core.h"

/* Adds the cards of CardStore.deck to the trunk, as new copies. */
int Ov006_AddDeckToTrunk(CardStore *store) {
    u32 i;

    for (i = 0; i < store->deck.deck.count; i++) {
        Ov006_MoveCards(store, LIST_TRUNK, NO_LIST, store->deck.deck.cards[i], 1);
    }
    for (i = 0; i < store->deck.deck.sideCount; i++) {
        Ov006_MoveCards(store, LIST_TRUNK, NO_LIST, store->deck.deck.side[i], 1);
    }
    for (i = 0; i < store->deck.deck.fusionCount; i++) {
        Ov006_MoveCards(store, LIST_TRUNK, NO_LIST, store->deck.deck.fusion[i], 1);
    }
    return 1;
}
