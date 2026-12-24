#include "../game/ov006_core.h"

/* The first place of a card, or 0 when it is not on the page. */
int Ov006_FindShownCard(CardStore *store, int list, int card, int copies) {
    CardEntry *entry = GetShownList(store, list, copies);
    int count;
    int i;

    if (copies != 0 && list != LIST_TRUNK) {
        count = store->copyCounts[list];
    } else {
        count = store->shownCounts[list];
    }
    for (i = 0; i < count; i++) {
        if (entry->id == card) {
            break;
        }
        entry++;
    }
    if (i >= count) {
        i = 0;
    }
    return i;
}
