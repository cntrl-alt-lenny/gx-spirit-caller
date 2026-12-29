#include "../game/ov006_core.h"

/* The first card that is in the deck, the side deck and the fusion deck more often than it may be,
 * or 0. With the flag of Save_IsGameCleared one forbidden card is allowed. */
int Ov006_FindCardOverLimit(CardStore *store) {
    CardEntry *entries;
    CardEntry *entry;
    int list;
    int count;
    int i;
    int inDeck;
    int inFusion;
    int amount;
    int limit;
    u32 oneAllowed = Save_IsGameCleared();
    int used = 0;

    for (list = 0; list < LISTS; list++) {
        if (list == LIST_TRUNK || list == LIST_RELATED) {
            continue;
        }
        switch (list) {
        case LIST_DECK:
            entries = store->deckCards;
            break;
        case LIST_SIDE:
            entries = store->sideCards;
            break;
        case LIST_FUSION:
            entries = store->fusionCards;
            break;
        }
        count = store->counts[list];
        for (i = 0; i < count; i++) {
            entry = &entries[i];
            inFusion = Ov006_CountCardsWithSameName(store, LIST_FUSION, entry->id, 0);
            inDeck = Ov006_CountCardsWithSameName(store, LIST_DECK, entry->id, 0);
            amount = inFusion + (inDeck + Ov006_CountCardsWithSameName(store, LIST_SIDE, entry->id, 0));
            limit = Card_GetDeckLimit(entry->id);
            if (amount > limit) {
                if (amount == 1 && limit == 0 && oneAllowed != 0 && used == 0) {
                    used = 1;
                } else {
                    return entry->id;
                }
            }
        }
    }
    return 0;
}
