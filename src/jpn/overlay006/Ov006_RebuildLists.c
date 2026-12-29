#include "../game/ov006_core.h"

/* All lists again, from the cards of the player and CardStore.deck. */
int Ov006_RebuildLists(CardStore *store) {
    int i;

    Ov006_ResetListsAndFillTrunk(store);
    Ov006_TakeDeckFromTrunk(store);
    for (i = 0; i < LISTS; i++) {
        Ov006_RebuildList(store, i);
    }
    return 1;
}
