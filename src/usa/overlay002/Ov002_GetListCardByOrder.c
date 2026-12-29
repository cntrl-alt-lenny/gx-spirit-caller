#include "../game/ov002_list.h"
#include "../game/ov002_list_actions.h"

/* A miss returns the entry at count, just beyond the populated part. */
Ov002CardWord *Ov002_GetListCardByOrder(int order) {
    Ov002CardList *list = &CARD_LIST;
    u32 i;

    for (i = 0; i < list->count; i++) {
        if (order == (list->areaAndOrder[i] >> 8)) {
            return &LIST_CARDS[i];
        }
    }
    return &LIST_CARDS[i];
}
