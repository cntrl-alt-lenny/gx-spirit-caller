#include "../game/ov006_core.h"

/* The deck for this duel, not the one in the saved game. */
int Ov006_InitStoreForSideExchange(CardStore *store) {
    int i;
    int j;

    Fill32(0, &gOv006_CardStore, sizeof(CardStore));
    Ov006_LoadGenres(store);
    Ov006_LoadCardLimits(store);
    Duel_GetDeck(gSharedState.player, &store->deck);
    store->anyCard = 1;
    Ov006_ResetListsAndFillTrunk(store);
    Ov006_TakeDeckFromTrunk(store);
    store->anyCard = 0;
    for (i = 0; i < LISTS; i++) {
        if (i == LIST_DECK || i == LIST_SIDE) {
            Ov006_SetSortOrder(store, i, SORT_FRAME);
            ClearFilters(store, i);
            Ov006_RebuildList(store, i);
        }
    }
    for (j = 0; j < LISTS; j++) {
        store->firstAmounts[j] = store->amounts[j];
    }
    return 1;
}
