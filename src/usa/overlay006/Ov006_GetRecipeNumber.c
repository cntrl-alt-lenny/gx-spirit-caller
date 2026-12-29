#include "../game/ov006_core.h"

/* The number that main has for a recipe, or -1. */
int Ov006_GetRecipeNumber(CardStore *store, int kind, int number) {
    if (Ov006_HasRecipe(store, kind, number, 0) == 0) {
        return -1;
    }
    switch (kind) {
    case RECIPE_OWN:
        return number;
    case RECIPE_SAMPLE:
        return store->sampleNumbers[number];
    case RECIPE_DECK:
    case RECIPE_DUEL:
    default:
        return -1;
    }
}
