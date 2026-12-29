#include "../game/ov006_core.h"

/* Puts the cards of a recipe into the lists, also those that the player does not have. Returns 0
 * when there is no such recipe. */
int Ov006_ShowRecipe(CardStore *store, int kind, int number) {
    int i;

    if (!Ov006_HasRecipe(store, kind, number, 0)) {
        return 0;
    }
    switch (kind) {
    case RECIPE_OWN:
        Copy32(&store->ownRecipes[number], &store->deck, sizeof(Deck));
        break;
    case RECIPE_SAMPLE:
        Copy32(&store->sampleRecipes[number], &store->deck, sizeof(Deck));
        break;
    case RECIPE_DECK:
        Copy32(&gSave.namedDeck, &store->deck, sizeof(Deck));
        break;
    case RECIPE_DUEL:
        Duel_GetDeck(number, &store->deck);
        break;
    }
    store->anyCard = 1;
    Ov006_ResetListsAndFillTrunk(store);
    Ov006_TakeDeckFromTrunk(store);
    store->anyCard = 0;
    for (i = 0; i < LISTS; i++) {
        if (i == LIST_TRUNK) {
            continue;
        }
        Ov006_SetSortOrder(store, i, SORT_FRAME);
        ClearFilters(store, i);
        Ov006_RebuildList(store, i);
    }
    store->shownKind = kind;
    store->shownNumber = number;
    return 1;
}
