#include "../game/ov006_core.h"

int Ov006_GetCardAmount(CardStore *store, int list, int card) {
    CardEntry key;
    CardEntry *entries;
    int count;
    int index;

    key.all = 0;
    key.id = card;
    entries = GetList(store, list);
    count = store->counts[list];
    index = 0;
    if (count > 0) {
        index = Array_FindSorted(&key, entries, count, sizeof(CardEntry), Ov006_CompareEntries);
    }
    if (index >= count) {
        return 0;
    }
    return entries[index].amount;
}
