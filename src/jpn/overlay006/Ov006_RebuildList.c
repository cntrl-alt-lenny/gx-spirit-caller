#include "../game/ov006_core.h"

/* Filters and sorts a list for the page. */
int Ov006_RebuildList(CardStore *store, int list) {
    int count;
    CardEntry *entries;

    Ov006_FilterList(store, list);
    Ov006_CopyList(store, list, 1);
    entries = GetShownList(store, list, 0);
    count = store->shownCounts[list];
    Ov006_ChooseSortKeys(store, list);
    if (store->onlySeen != 0) {
        Runtime_SortArray(entries, count, sizeof(CardEntry), Ov006_CompareCardsKnownFirst);
    } else {
        Runtime_SortArray(entries, count, sizeof(CardEntry), Ov006_CompareCards);
    }
    Ov006_IndexSections(store, list);
    return 1;
}
