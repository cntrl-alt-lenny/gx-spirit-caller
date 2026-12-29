#include "../game/ov006_core.h"

/* Count copies in the selected list that share the queried card's deck-limit group.
 * If supplied, found receives one card ID per copy. */
int Ov006_CountCardsWithSameName(CardStore *store, int list, int card, int *found) {
    int j;
    int count;
    int amount;
    int i;
    CardEntry *entry;

    switch (list) {
    case LIST_TRUNK:
        entry = store->trunk;
        break;
    case LIST_DECK:
        entry = store->deckCards;
        break;
    case LIST_SIDE:
        entry = store->sideCards;
        break;
    case LIST_FUSION:
        entry = store->fusionCards;
        break;
    case LIST_RELATED:
        entry = store->relatedCards;
        break;
    }
    count = store->counts[list];
    amount = 0;
    for (i = 0; i < count; i++) {
        if (Card_HasSameName(card, entry->id)) {
            if (found) {
                for (j = 0; j < entry->amount; j++) {
                    found[amount + j] = entry->id;
                }
            }
            amount += entry->amount;
        }
        entry++;
    }
    return amount;
}
