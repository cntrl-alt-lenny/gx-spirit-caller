#include "../game/ov006_core.h"

/* How many percent of its cards the player has. */
int Ov006_GetRecipePercent(CardStore *store, int kind, int number) {
    if (Ov006_HasRecipe(store, kind, number, 0) == 0) {
        return 0;
    }
    switch (kind) {
    case RECIPE_OWN:
        return store->ownPercents[number];
    case RECIPE_SAMPLE:
        return store->samplePercents[number];
    case RECIPE_DECK:
        return 100;
    case RECIPE_DUEL:
    default:
        return 0;
    }
}
