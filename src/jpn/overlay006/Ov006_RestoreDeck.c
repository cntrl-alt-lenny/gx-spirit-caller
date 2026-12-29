#include "../game/ov006_core.h"

/* Undoes Ov006_KeepDeck. */
int Ov006_RestoreDeck(CardStore *store) {
    int i;
    int j;

    Copy32(&store->packed, &store->deck, sizeof(Deck));
    store->anyCard = 1;
    Ov006_ResetListsAndFillTrunk(store);
    Ov006_TakeDeckFromTrunk(store);
    store->anyCard = 0;
    for (i = 0; i < LISTS; i++) {
        if (i != LIST_TRUNK) {
            gOv006_SortOrders[i] = store->keptSorts[i];
            for (j = 0; j < FILTERS; j++) {
                gOv006_Filters[i][j] = store->keptFilters[i][j];
            }
            Ov006_RebuildList(store, i);
        }
    }
    return 1;
}
