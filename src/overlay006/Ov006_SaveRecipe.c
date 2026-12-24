#include "game/ov006_core.h"

/* Saves the deck as a recipe. */
int Ov006_SaveRecipe(CardStore *store, int number) {
    Ov006_PackDeck(store);
    Copy32(&store->packed, &store->ownRecipes[number], sizeof(Deck));
    store->ownPercents[number] = Deck_GetOwnedPercent(&store->packed.deckCount);
    store->hasOwn[number / 32] |= 1 << (number % 32);
    Recipe_Save(RECIPE_OWN, number, &store->packed);
    return 1;
}
