#include "../game/ov006_core.h"

int Ov006_FilterList(CardStore *store, int list) {
    int i;
    int count;
    int n;
    short *filters;
    CardEntry *from;
    CardEntry *to;

    switch (list) {
    case LIST_TRUNK:
        to = store->trunkFiltered;
        from = store->trunk;
        break;
    case LIST_DECK:
        to = store->deckFiltered;
        from = store->deckCards;
        break;
    case LIST_SIDE:
        to = store->sideFiltered;
        from = store->sideCards;
        break;
    case LIST_FUSION:
        to = store->fusionFiltered;
        from = store->fusionCards;
        break;
    case LIST_RELATED:
        to = store->relatedFiltered;
        from = store->relatedCards;
        break;
    }
    count = store->counts[list];
    filters = gOv006_Filters[list];
    gOv006_Order.filterMask = 0;
    for (i = 0; i < FILTERS; i++) {
        if (filters[i] >= 0) {
            gOv006_Order.filterMask |= 1 << i;
        }
    }
    n = 0;
    for (i = 0; i < count; i++, from++) {
        if (Ov006_PassesFilters(list, from->id)) {
            to->id = from->id;
            to->amount = from->amount;
            to++;
            n++;
        }
    }
    store->filteredCounts[list] = n;
    return 1;
}
