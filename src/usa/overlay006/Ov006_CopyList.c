#include "../game/ov006_core.h"

/* Copies a list, or what the filters left of it, to where it is sorted for the page. */
int Ov006_CopyList(CardStore *store, int list, int filtered) {
    CardEntry *from;
    CardEntry *to;
    u16 count;

    switch (list) {
    case LIST_TRUNK:
        from = filtered ? store->trunkFiltered : store->trunk;
        to = store->trunkShown;
        Copy32(from, to, TRUNK_SIZE * sizeof(CardEntry));
        break;
    case LIST_DECK:
        from = filtered ? store->deckFiltered : store->deckCards;
        to = store->deckShown;
        Copy32(from, to, LIST_SIZE * sizeof(CardEntry));
        break;
    case LIST_SIDE:
        from = filtered ? store->sideFiltered : store->sideCards;
        to = store->sideShown;
        Copy32(from, to, LIST_SIZE * sizeof(CardEntry));
        break;
    case LIST_FUSION:
        from = filtered ? store->fusionFiltered : store->fusionCards;
        to = store->fusionShown;
        Copy32(from, to, LIST_SIZE * sizeof(CardEntry));
        break;
    case LIST_RELATED:
        from = filtered ? store->relatedFiltered : store->relatedCards;
        to = store->relatedShown;
        Copy32(from, to, RELATED_SIZE * sizeof(CardEntry));
        break;
    default:
        break;
    }
    if (filtered) {
        count = store->filteredCounts[list];
    } else {
        count = store->counts[list];
    }
    store->shownCounts[list] = count;
    return 1;
}
