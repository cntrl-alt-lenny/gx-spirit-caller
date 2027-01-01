#include "game/ov006_core.h"

/* Takes any pointer, as Ov006_CompareEntries does: with a CardEntry pointer, or with
 * entries[index].id in the loops, the compiler makes other code. */
static inline int GetId(const void *entry) {
    return ((const CardEntry *)entry)->id;
}

/* Adds copies of a card to a list, at its place by card number; nothing to do for NO_LIST. */
static inline void AddCopies(CardStore *store, int to, CardEntry *key, int card, int amount) {
    int count;
    CardEntry *entries;
    int index;
    int i;

    switch (to) {
    case LIST_TRUNK:
        entries = store->trunk;
        break;
    case LIST_DECK:
        entries = store->deckCards;
        break;
    case LIST_SIDE:
        entries = store->sideCards;
        break;
    case LIST_FUSION:
        entries = store->fusionCards;
        break;
    case LIST_RELATED:
        entries = store->relatedCards;
        break;
    default:
        return;
    }
    count = store->counts[to];
    index = 0;
    if (count > 0) {
        index = Array_FindSorted(key, entries, count, sizeof(CardEntry), Ov006_CompareEntries);
    }
    if (index >= count) {
        if (count == 0) {
            entries[0].id = card;
            entries[0].amount = amount;
            store->counts[to] = 1;
        } else {
            index = gSharedState.searchPlace;
            if (entries[index].id < card) {
                while (index < count - 1 && GetId(&entries[index + 1]) < card) {
                    index++;
                }
                for (i = count - 1; i >= index + 1; i--) {
                    entries[i + 1].all = entries[i].all;
                }
                index++;
            } else {
                while (index > 0 && GetId(&entries[index - 1]) > card) {
                    index--;
                }
                for (i = count - 1; i >= index; i--) {
                    entries[i + 1].all = entries[i].all;
                }
            }
            entries[index].id = card;
            entries[index].amount = amount;
            store->counts[to] = count + 1;
        }
        store->amounts[to] += amount;
    } else {
        CardEntry *entry = &entries[index];
        int oldAmount = entry->amount;

        if (oldAmount + amount >= MAX_AMOUNT) {
            store->amounts[to] += MAX_AMOUNT - oldAmount;
            entry->amount = MAX_AMOUNT;
        } else {
            entry->amount = oldAmount + amount;
            store->amounts[to] += amount;
        }
    }
}

/* Moves copies of a card between two lists, which stay sorted by card number. From NO_LIST the
 * copies come out of nothing. Returns 0 when there are not enough and anyCard is not set. */
int Ov006_MoveCards(CardStore *store, int to, int from, int card, int amount) {
    CardEntry *entries;
    int count;
    int index;
    int i;
    CardEntry key;

    key.all = 0;
    key.id = card;
    switch (from) {
    case LIST_TRUNK:
        entries = store->trunk;
        break;
    case LIST_DECK:
        entries = store->deckCards;
        break;
    case LIST_SIDE:
        entries = store->sideCards;
        break;
    case LIST_FUSION:
        entries = store->fusionCards;
        break;
    case LIST_RELATED:
        entries = store->relatedCards;
        break;
    default:
        goto addCopies;
    }

    count = store->counts[from];
    index = 0;
    if (count > 0) {
        index = Array_FindSorted(&key, entries, count, sizeof(CardEntry), Ov006_CompareEntries);
    }
    if (index >= count) {
        if (!store->anyCard) {
            return 0;
        }
    } else {
        CardEntry *entry = &entries[index];

        if (!store->anyCard && entry->amount - amount < 0) {
            return 0;
        }
        if (entry->amount - amount <= 0) {
            store->amounts[from] -= entry->amount;
            if (from == LIST_TRUNK && !store->dropEmpty) {
                entry->amount = 0;
            } else {
                for (i = index + 1; i < count; i++) {
                    entries[i - 1].all = entries[i].all;
                }
                store->counts[from] = count - 1;
            }
        } else {
            entry->amount -= amount;
            store->amounts[from] -= amount;
        }
    }

addCopies:
    AddCopies(store, to, &key, card, amount);
    return 1;
}
