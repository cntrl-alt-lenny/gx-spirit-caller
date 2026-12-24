/* Ov002_ListCards: search the table for card_id and call the card's function, if it has one,
 * with the original arguments. Return the result field, which that function may have set. */
#include "game/ov002_card_tables.h"

struct ctrl { char _a[0xc]; int f_c; };
extern struct ctrl data_ov002_022cdc78;

int Ov002_ListCards(int ctx, int card_id, int arg2) {
    int idx = func_ov002_02253638((unsigned short)card_id);
    data_ov002_022cdc78.f_c = 0;
    if (idx >= 0)
        data_ov002_022cad34[idx].function(ctx, card_id, arg2);
    return data_ov002_022cdc78.f_c;
}
