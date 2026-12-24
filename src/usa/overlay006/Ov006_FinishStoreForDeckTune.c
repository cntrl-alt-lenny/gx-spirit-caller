#include "../game/ov006_core.h"

/* The new deck becomes the first of the decks for a duel. */
int Ov006_FinishStoreForDeckTune(CardStore *store) {
    Ov006_PackDeck(store);
    Duel_SetDeck(0, &store->packed);
    Ov006_FreeGenres(store);
    return 1;
}
