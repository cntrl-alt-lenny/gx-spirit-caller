#include "../game/ov006_core.h"

/* Every card goes back to the trunk. */
int Ov006_EmptyDeck(CardStore *store) {
    int i;

    Ov006_ResetListsAndFillTrunk(store);
    for (i = 0; i < LISTS; i++) {
        Ov006_RebuildList(store, i);
    }
    return 1;
}
