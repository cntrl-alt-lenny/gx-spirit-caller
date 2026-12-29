#include "../game/ov006_core.h"

int Ov006_InitStoreForDeckEdit(CardStore *store) {
    int i;

    Fill32(0, &gOv006_CardStore, sizeof(CardStore));
    Ov006_LoadGenres(store);
    Ov006_AllocRelatedCards(store);
    Ov006_LoadRecipes(store);
    Ov006_LoadCardLimits(store);
    Copy32(&gSave_NamedDeck, &store->deck, sizeof(Deck));

    Ov006_SetSortOrder(store, LIST_TRUNK, SORT_NAME);
    Ov006_SetSortOrder(store, LIST_DECK, SORT_FRAME);
    Ov006_SetSortOrder(store, LIST_SIDE, SORT_FRAME);
    Ov006_SetSortOrder(store, LIST_FUSION, SORT_FRAME);
    Ov006_SetSortOrder(store, LIST_RELATED, SORT_FRAME);
    for (i = 0; i < LISTS; i++) {
        ClearFilters(store, i);
    }
    Ov006_RebuildLists(store);
    for (i = 0; i < LISTS; i++) {
        store->firstAmounts[i] = store->amounts[i];
    }
    return 1;
}
