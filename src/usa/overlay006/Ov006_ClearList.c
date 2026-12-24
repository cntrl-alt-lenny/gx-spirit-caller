#include "../game/ov006_core.h"

int Ov006_ClearList(CardStore *store, int list, int filtered) {
    CardEntry *entries;

    switch (list) {
    case LIST_TRUNK:
        if (filtered) {
            entries = store->trunkFiltered;
        } else {
            entries = store->trunk;
        }
        Fill32(0, entries, TRUNK_SIZE * sizeof(CardEntry));
        break;
    case LIST_DECK:
        if (filtered) {
            entries = store->deckFiltered;
        } else {
            entries = store->deckCards;
        }
        Fill32(0, entries, LIST_SIZE * sizeof(CardEntry));
        break;
    case LIST_SIDE:
        if (filtered) {
            entries = store->sideFiltered;
        } else {
            entries = store->sideCards;
        }
        Fill32(0, entries, LIST_SIZE * sizeof(CardEntry));
        break;
    case LIST_FUSION:
        if (filtered) {
            entries = store->fusionFiltered;
        } else {
            entries = store->fusionCards;
        }
        Fill32(0, entries, LIST_SIZE * sizeof(CardEntry));
        break;
    case LIST_RELATED:
        if (filtered) {
            entries = store->relatedFiltered;
        } else {
            entries = store->relatedCards;
        }
        Fill32(0, entries, RELATED_SIZE * sizeof(CardEntry));
        break;
    }
    if (filtered) {
        store->filteredCounts[list] = 0;
    } else {
        store->counts[list] = 0;
        store->amounts[list] = 0;
    }
    return 1;
}
