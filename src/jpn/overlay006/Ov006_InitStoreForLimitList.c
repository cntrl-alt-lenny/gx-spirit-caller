#include "../game/ov006_core.h"

#define FIRST_GOD 4998                      /* the card numbers 4998 to 5000 */

/* Each card with a limit is twice in the trunk, so that one stays there when the other goes to the
 * list of its limit. The three gods are only there when the player has obtained them. */
int Ov006_InitStoreForLimitList(CardStore *store) {
    int i;
    int j;
    int count;
    int amount;
    int card;
    int index;

    Fill32(0, &gOv006_CardStore, sizeof(CardStore));
    Ov006_LoadGenres(store);
    Ov006_LoadCardLimits(store);
    for (i = 0; i < LISTS; i++) {
        Ov006_ClearList(store, i, 0);
    }

    count = 0;
    amount = 0;
    /* Unlike the other card lists, the original also asks for the card past the end. */
    for (index = 1; index <= gCardTableLength; index++) {
        card = Card_GetId(index);
        if ((u32)(card - FIRST_GOD) > 2 || Card_WasObtained(card) != 0) {
            int limit = Card_GetDeckLimit(card);

            if (limit < 3) {
                CardEntry *entry = &store->trunk[count];

                entry->id = card;
                amount += (entry->amount = 2);
                count++;
            }
        }
    }
    store->counts[LIST_TRUNK] = count;
    store->amounts[LIST_TRUNK] = amount;
    for (i = 0; i < count; i++) {
        CardEntry *source = &store->trunk[i];
        int limit = Card_GetDeckLimit(source->id);

        Ov006_MoveCards(store, limit + 1, LIST_TRUNK, source->id, 1);
    }

    for (i = 0; i < LISTS; i++) {
        Ov006_SetSortOrder(store, i, SORT_LIMIT);
        ClearFilters(store, i);
        Ov006_RebuildList(store, i);
    }
    for (j = 0; j < LISTS; j++) {
        store->firstAmounts[j] = store->amounts[j];
    }
    return 1;
}
