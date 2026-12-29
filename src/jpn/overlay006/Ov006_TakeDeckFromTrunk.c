#include "../game/ov006_core.h"

/* Moves the cards of CardStore.deck out of the trunk into the lists. */
int Ov006_TakeDeckFromTrunk(CardStore *store) {
    u32 i;

    for (i = 0; i < store->deck.deck.count; i++) {
        Ov006_MoveCards(store, LIST_DECK, LIST_TRUNK, store->deck.deck.cards[i], 1);
    }
    for (i = 0; i < store->deck.deck.sideCount; i++) {
        Ov006_MoveCards(store, LIST_SIDE, LIST_TRUNK, store->deck.deck.side[i], 1);
    }
    for (i = 0; i < store->deck.deck.fusionCount; i++) {
        Ov006_MoveCards(store, LIST_FUSION, LIST_TRUNK, store->deck.deck.fusion[i], 1);
    }
    return 1;
}
