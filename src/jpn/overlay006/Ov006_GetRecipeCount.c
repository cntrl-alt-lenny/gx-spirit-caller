#include "../game/ov006_core.h"

int Ov006_GetRecipeCount(CardStore *store, int kind) {
    switch (kind) {
    case RECIPE_OWN:
        return store->ownCount;
    case RECIPE_SAMPLE:
        return store->sampleCount;
    default:
        return 0;
    }
}
