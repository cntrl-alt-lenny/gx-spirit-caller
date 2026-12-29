#include "../game/ov006_core.h"

/* Only the cards that the player has go into the deck. */
int Ov006_LoadRecipeIntoDeck(CardStore *store, int kind, int number) {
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
    Ov006_RebuildLists(store);
    return 1;
}
