#include "../game/ov006_core.h"

/* Moves copies of a card as Ov006_MoveCards does, and brings what the page shows of both lists up to
 * date. Returns 0 when the card could not be moved. */
int Ov006_MoveAndShowCards(CardStore *store, int to, int from, int card, int amount) {
    CardEntry *entries;
    int j;
    int index;
    int left;
    int i;
    u16 *fromCount;
    u16 *toCount;
    CardEntry key;

    if (!Ov006_MoveCards(store, to, from, card, amount)) {
        return 0;
    }
    /* &store->shownCounts[from] and [to]; written like that the sum is made in another order. */
    fromCount = (u16 *)((char *)store + from * 2 + (u32)((CardStore *)0)->shownCounts);
    toCount = (u16 *)((char *)store + to * 2 + (u32)((CardStore *)0)->shownCounts);
    for (i = 0; i < LISTS; i++) {
        if (i == to || i == from) {
            Ov006_FilterList(store, i);
            key.all = 0;
            key.id = card;
            if (Ov006_PassesFilters(i, card)) {
                if (i == from) {
                    int count;

                    switch (from) {
                    case LIST_TRUNK:
                        entries = store->trunkShown;
                        break;
                    case LIST_DECK:
                        entries = store->deckShown;
                        break;
                    case LIST_SIDE:
                        entries = store->sideShown;
                        break;
                    case LIST_FUSION:
                        entries = store->fusionShown;
                        break;
                    case LIST_RELATED:
                        entries = store->relatedShown;
                        break;
                    }
                    count = *fromCount;
                    Ov006_ChooseSortKeys(store, from);
                    index = 0;
                    if (count > 0) {
                        index = Array_FindSorted(&key, entries, count, sizeof(CardEntry),
                            Ov006_CompareCards);
                    }
                    if (index < count) {
                        left = entries[index].amount - amount;
                        if (left <= 0) {
                            if (from == LIST_TRUNK && store->dropEmpty == 0) {
                                entries[index].amount = 0;
                            } else {
                                for (j = index + 1; j < count; j++) {
                                    entries[j - 1].all = entries[j].all;
                                }
                                *fromCount = count - 1;
                            }
                        } else {
                            entries[index].amount = left;
                        }
                    }
                } else if (i == to) {
                    int count;

                    switch (to) {
                    case LIST_TRUNK:
                        entries = store->trunkShown;
                        break;
                    case LIST_DECK:
                        entries = store->deckShown;
                        break;
                    case LIST_SIDE:
                        entries = store->sideShown;
                        break;
                    case LIST_FUSION:
                        entries = store->fusionShown;
                        break;
                    case LIST_RELATED:
                        entries = store->relatedShown;
                        break;
                    }
                    count = *toCount;
                    Ov006_ChooseSortKeys(store, to);
                    index = 0;
                    if (count > 0) {
                        index = Array_FindSorted(&key, entries, count, sizeof(CardEntry),
                            Ov006_CompareCards);
                    }
                    if (index >= count) {
                        if (count == 0) {
                            entries[0].id = card;
                            entries[0].amount = amount;
                            *toCount = 1;
                        } else {
                            index = gSharedState.searchPlace;
                            if (Ov006_CompareCards(&entries[index], &key) < 0) {
                                while (index < count - 1
                                        && Ov006_CompareCards(&entries[index + 1], &key) < 0) {
                                    index++;
                                }
                                for (j = count - 1; j >= index + 1; j--) {
                                    entries[j + 1].all = entries[j].all;
                                }
                                index++;
                            } else {
                                while (index > 0
                                        && Ov006_CompareCards(&entries[index - 1], &key) > 0) {
                                    index--;
                                }
                                for (j = count - 1; j >= index; j--) {
                                    entries[j + 1].all = entries[j].all;
                                }
                            }
                            entries[index].id = card;
                            entries[index].amount = amount;
                            *toCount = count + 1;
                        }
                    } else {
                        left = entries[index].amount;
                        left += amount;
                        if (left >= MAX_AMOUNT) {
                            entries[index].amount = MAX_AMOUNT;
                        } else {
                            entries[index].amount = left;
                        }
                    }
                }
                Ov006_IndexSections(store, i);
            }
        }
    }
    return 1;
}
