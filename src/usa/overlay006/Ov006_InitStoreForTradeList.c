#include "../game/ov006_core.h"

/* The trunk without the cards of the player's deck. The cards for the trade are in the list of the
 * deck; they come from the first of the decks for a duel, where Ov006_FinishStoreForTradeList puts
 * them. */
int Ov006_InitStoreForTradeList(CardStore *store) {
    int i;
    int j;

    Fill32(0, &gOv006_CardStore, sizeof(CardStore));
    Ov006_LoadGenres(store);
    Ov006_LoadCardLimits(store);
    Copy32(&gSave.namedDeck, &store->deck, sizeof(Deck));
    Ov006_ResetListsAndFillTrunk(store);
    Ov006_TakeDeckFromTrunk(store);
    for (i = 0; i < LISTS; i++) {
        if (i != LIST_TRUNK) {
            Ov006_ClearList(store, i, 0);
        }
    }
    Duel_GetDeck(0, &store->deck);
    Ov006_TakeDeckFromTrunk(store);

    for (i = 0; i < LISTS; i++) {
        Ov006_SetSortOrder(store, i, SORT_NAME);
        ClearFilters(store, i);
        Ov006_RebuildList(store, i);
    }
    for (j = 0; j < LISTS; j++) {
        store->firstAmounts[j] = store->amounts[j];
    }
    return 1;
}
