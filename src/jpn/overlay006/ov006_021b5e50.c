#include "../game/ov006_core.h"

int Ov006_FinishStoreForRecipes(CardStore *store) {
    Ov006_FreeGenres(store);
    return 1;
}
