#include "../game/ov006_core.h"

/* With onlyAsk relatedCount is just 0 or 1. With fillList the cards also become the list for the
 * page. */
int Ov006_FindRelatedCards(CardStore *store, int card, int onlyAsk, int fillList) {
    int i;

    if (onlyAsk) {
        store->relatedCount = Card_ListLinked(card, 0) != 0;
        return 1;
    }
    store->relatedCount = Card_ListLinked(card, store->related);
    Runtime_SortArray(store->related, store->relatedCount, sizeof(u16), Ov006_CompareCardIds);
    store->relatedCount = Array_RemoveAdjacentDuplicates(store->related, store->relatedCount, sizeof(u16),
        Ov006_CompareCardIds);
    if (fillList) {
        Ov006_ClearList(store, LIST_RELATED, 0);
        for (i = 0; i < store->relatedCount; i++) {
            if (i >= RELATED_SIZE) {
                break;
            }
            Ov006_MoveCards(store, LIST_RELATED, NO_LIST, Ov006_GetRelatedCard(store, i), 1);
        }
        /* The original keeps the full count even when only RELATED_SIZE cards moved. */
        store->counts[LIST_RELATED] = store->relatedCount;
        store->amounts[LIST_RELATED] = store->relatedCount;
        Ov006_RebuildList(store, LIST_RELATED);
    }
    return 1;
}
