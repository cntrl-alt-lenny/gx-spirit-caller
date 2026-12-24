#include "../game/ov006_core.h"

int Ov006_FinishStoreForTradeList(CardStore *store, int save) {
    if (save != 0) {
        Ov006_PackDeck(store);
        Duel_SetDeck(0, &store->packed);
    }
    Ov006_FreeGenres(store);
    return 1;
}
