#include "game/ov002_areas.h"

/* Ov002_ListCardsForCommonSoul: kind-11 post if func_0202f430 of the idx card holds and
 * func_ov002_021ca440 holds. */
#include "ov002_core.h"
extern int func_0202f430(int card);
extern int func_ov002_021ca440(int player, int id);
void Ov002_ListCardsForCommonSoul(int player, int arg1, int idx) {
    int id = ((struct Ov002Slot *)((char *)data_ov002_022cf16c + (player & 1) * 0x868 + idx * 4 + 288))->id;
    if (func_0202f430(id) == 0)
        return;
    if (func_ov002_021ca440(player, id) == 0)
        return;
    Ov002_AddToCardList(player, HAND, idx);
}
