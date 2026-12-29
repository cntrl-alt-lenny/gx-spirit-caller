#include "../game/ov006_core.h"

/* Empties all lists and puts the cards of the player into the trunk, with those that the player has
 * obtained but has no copy of. */
int Ov006_ResetListsAndFillTrunk(CardStore *store) {
    int j;
    int count;
    int copies;
    int amount;
    int card;
    int index;

    for (j = 0; j < LISTS; j++) {
        Ov006_ClearList(store, j, 0);
    }
    count = 0;
    amount = 0;
    for (index = 1; index < gCardTableLength; index++) {
        card = Card_GetId(index);
        copies = Card_GetOwnedCount(card);
        if (copies > 0 || Card_WasObtained(card) != 0) {
            CardEntry *entry = &store->trunk[count];

            entry->id = card;
            entry->amount = copies;
            amount += copies;
            count++;
        }
    }
    store->counts[LIST_TRUNK] = count;
    store->amounts[LIST_TRUNK] = amount;
    return 1;
}
