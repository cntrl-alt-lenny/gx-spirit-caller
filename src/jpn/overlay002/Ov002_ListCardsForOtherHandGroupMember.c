#include "game/ov002_areas.h"

/* Ov002_ListCardsForOtherHandGroupMember: kind-11 post if func_0202f184 of the idx card holds, the
 * card differs from arg1, and func_ov002_021ca360 holds. */
#include "ov002_core.h"
extern int func_0202f184(int card);
extern int func_ov002_021ca360(int player, int id);
void Ov002_ListCardsForOtherHandGroupMember(int player, int arg1, int idx) {
    int id = ((struct Ov002Slot *)((char *)data_ov002_022cf08c + (player & 1) * 0x868 + idx * 4 + 288))->id;
    if (func_0202f184(id) == 0 || id == arg1)
        return;
    if (func_ov002_021ca360(player, id) == 0)
        return;
    Ov002_AddToCardList(player, HAND, idx);
}
