#include "../game/ov006_core.h"

int Ov006_DeleteRecipe(CardStore *store, int number) {
    Fill32(0, &store->ownRecipes[number], sizeof(Deck));
    store->ownPercents[number] = 0;
    store->hasOwn[number / 32] &= ~(1 << (number % 32));
    Recipe_Delete(RECIPE_OWN, number);
    return 1;
}
