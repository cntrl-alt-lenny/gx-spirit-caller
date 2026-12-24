#include "../game/ov006_core.h"

extern const char gOv006_PathDeckSS9801[], gOv006_PathDeckSS9802[];
enum { TEXT_DECK_NAME = 1158 };

/* The first of the two decks is the deck, the second one is the trunk. */
int Ov006_InitStoreForDeckTune(CardStore *store) {
    int i;
    int j;

    Fill32(0, &gOv006_CardStore, sizeof(CardStore));
    store->dropEmpty = 1;
    Ov006_LoadGenres(store);
    Ov006_LoadCardLimits(store);

    Fill32(0, &store->deck, sizeof(Deck));
    store->deck.language = gSave.language;
    sprintf(store->deck.name, GameText_Get(TEXT_DECK_NAME));
    Deck_Load(&store->deck.deckCount, gOv006_PathDeckSS9801);
    Ov006_AddDeckToTrunk(store);
    Ov006_TakeDeckFromTrunk(store);
    Deck_Load(&store->deck.deckCount, gOv006_PathDeckSS9802);
    Ov006_AddDeckToTrunk(store);

    for (i = 0; i < LISTS; i++) {
        Ov006_SetSortOrder(store, i, SORT_FRAME);
        ClearFilters(store, i);
        Ov006_RebuildList(store, i);
    }
    for (j = 0; j < LISTS; j++) {
        store->firstAmounts[j] = store->amounts[j];
    }
    return 1;
}
