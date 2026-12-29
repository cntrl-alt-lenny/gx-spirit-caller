#include "../game/ov006_core.h"

/* The deck goes back into the saved game. */
int Ov006_FinishStoreForDeckEdit(CardStore *store) {
    Ov006_PackDeck(store);
    Copy32(&store->packed, &gSave_NamedDeck, sizeof(Deck));
    Ov006_FreeRelatedCards(store);
    Ov006_FreeGenres(store);
    return 1;
}
