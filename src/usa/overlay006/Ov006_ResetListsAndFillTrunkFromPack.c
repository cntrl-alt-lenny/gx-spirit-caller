#include "../game/ov006_core.h"

/* Clear the lists and add one of each pack card. Pack 0 covers all obtained cards. */
int Ov006_ResetListsAndFillTrunkFromPack(CardStore *store, int pack) {
    int i;
    int count;
    int amount;
    u32 card;
    int index;
    int belongs;

    for (i = 0; i < LISTS; i++) {
        Ov006_ClearList(store, i, 0);
    }
    count = 0;
    amount = 0;
    for (index = 1; index < gCardTableLength; index++) {
        card = Card_GetId(index);
        if (pack == 0) {
            belongs = Card_WasObtained(card) != 0;
        } else {
            belongs = pack == Card_GetPack(card);
        }
        if (belongs) {
            CardEntry *entry = &store->trunk[count];

            entry->id = card;
            entry->amount = 1;
            amount++;
            count++;
        }
    }
    store->counts[LIST_TRUNK] = count;
    store->amounts[LIST_TRUNK] = amount;
    return 1;
}
