/* func_ov002_02248f60: kind-11 post if the idx card shares Card_GetType type
 * with arg1 and func_ov002_021ca440 holds. */
#include "ov002_core.h"
extern int Card_GetType(int a);
extern int func_ov002_021ca440(int player, int id);
void func_ov002_02248f60(int player, int arg1, int idx) {
    int id = ((struct Ov002Slot *)((char *)data_ov002_022cf16c + (player & 1) * 0x868 + idx * 4 + 288))->id;
    if (Card_GetType(id) != Card_GetType(arg1))
        return;
    if (func_ov002_021ca440(player, id) == 0)
        return;
    Ov002_AddToCardList(player, 11, idx);
}
