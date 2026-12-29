#include "../game/ov006_core.h"

/* Fills the trunk with the cards of a pack, or with every card that the player has obtained (0). */
int Ov006_ShowPackCards(CardStore *store, int pack) {
    int i;

    Ov006_ResetListsAndFillTrunkFromPack(store, pack);
    store->onlySeen = (pack != 0);
    for (i = 0; i < LISTS; i++) {
        if (i != LIST_TRUNK) {
            continue;
        }
        Ov006_SetSortOrder(store, i, SORT_FRAME);
        ClearFilters(store, i);
        Ov006_RebuildList(store, i);
    }
    store->shownNumber = pack;
    return 1;
}
