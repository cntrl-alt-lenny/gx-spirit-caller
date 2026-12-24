#include "../game/ov006_core.h"

Deck *Ov006_GetRecipe(CardStore *store, int kind, int number) {
    switch (kind) {
    case RECIPE_OWN:
        return &store->ownRecipes[number];
    case RECIPE_SAMPLE:
        return &store->sampleRecipes[number];
    case RECIPE_DECK:
        return &store->deck;
    case RECIPE_DUEL:
        return &store->packed;
    default:
        return 0;
    }
}
