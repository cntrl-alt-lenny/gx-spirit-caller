#include "../game/ov006_core.h"

int Ov006_FinishStoreForLimitList(CardStore *store) {
    Ov006_FreeGenres(store);
    return 1;
}
