#include "../game/ov006_core.h"

int Ov006_KeepDeck(CardStore *store) {
    int i;
    int j;

    Ov006_PackDeck(store);
    for (i = 0; i < LISTS; i++) {
        if (i != LIST_TRUNK) {
            store->keptSorts[i] = gOv006_SortOrders[i];
            for (j = 0; j < FILTERS; j++) {
                store->keptFilters[i][j] = gOv006_Filters[i][j];
            }
        }
    }
    return 1;
}
