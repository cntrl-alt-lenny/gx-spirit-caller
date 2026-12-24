#include "../game/ov006_core.h"

/* With askMain the number is that of main, and the saved game decides. */
int Ov006_HasRecipe(CardStore *store, int kind, int number, int askMain) {
    switch (kind) {
    case RECIPE_OWN:
        if (askMain != 0) {
            if (Recipe_IsAvailable(RECIPE_OWN, number) == 0) {
                return 0;
            }
        } else {
            if ((store->hasOwn[number / 32] & (1 << (number % 32))) == 0) {
                return 0;
            }
        }
        break;
    case RECIPE_SAMPLE:
        if (askMain != 0) {
            if (Recipe_IsAvailable(RECIPE_SAMPLE, number) == 0) {
                return 0;
            }
        } else {
            if ((store->hasSample[number / 32] & (1 << (number % 32))) == 0) {
                return 0;
            }
        }
        break;
    }
    return 1;
}
