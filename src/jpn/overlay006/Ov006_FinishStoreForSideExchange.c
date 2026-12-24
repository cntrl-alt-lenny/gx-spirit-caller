#include "../game/ov006_core.h"

int Ov006_FinishStoreForSideExchange(CardStore *store, int save) {
    if (save != 0) {
        Ov006_PackDeck(store);
        Duel_SetDeck(gSharedState.player, &store->packed);
    }
    Ov006_FreeGenres(store);
    return 1;
}
