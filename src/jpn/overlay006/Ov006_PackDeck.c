#include "../game/ov006_core.h"

/* Writes the lists, and the name of the deck, to CardStore.packed. As `for` loops the three would
 * have other registers than the original. */
int Ov006_PackDeck(CardStore *store) {
    Fill32(0, &store->packed, sizeof(Deck));
    MI_CpuCopyBytes(store->deck.name, store->packed.name, sizeof(store->deck.name));
    store->packed.language = store->deck.language;
    {
        int count;
        int n;
        int i;
        int j;
        CardEntry *entry;

        n = 0;
        count = store->counts[LIST_DECK];
        i = 0;
        if (count > 0) {
            entry = store->deckCards;
            do {
                for (j = 0; j < entry->amount; j++) {
                    store->packed.deck.cards[n] = entry->id;
                    n++;
                }
                i++;
                entry++;
            } while (i < count);
        }
        store->packed.deck.count = n;
    }
    {
        int count;
        int n;
        int i;
        CardEntry *entry;
        int j;

        count = store->counts[LIST_SIDE];
        n = 0;
        i = 0;
        if (count > 0) {
            entry = store->sideCards;
            do {
                for (j = 0; j < entry->amount; j++) {
                    store->packed.deck.side[n] = entry->id;
                    n++;
                }
                i++;
                entry++;
            } while (i < count);
        }
        store->packed.deck.sideCount = n;
    }
    {
        int count;
        int n;
        int i;
        CardEntry *entry;
        int j;

        count = store->counts[LIST_FUSION];
        n = 0;
        i = 0;
        if (count > 0) {
            entry = store->fusionCards;
            do {
                for (j = 0; j < entry->amount; j++) {
                    store->packed.deck.fusion[n] = entry->id;
                    n++;
                }
                i++;
                entry++;
            } while (i < count);
        }
        store->packed.deck.fusionCount = n;
    }
    return 1;
}
