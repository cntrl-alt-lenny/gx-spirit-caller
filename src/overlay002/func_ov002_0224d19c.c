/* func_ov002_0224d19c: kind-11 post gated by Card_IsNormalMonster of the idx card. */
#include "ov002_core.h"
extern int Card_IsNormalMonster(int a);
void func_ov002_0224d19c(int player, int arg1, int idx) {
    int id = ((struct Ov002Slot *)((char *)data_ov002_022cf16c + (player & 1) * 0x868 + idx * 4 + 288))->id;
    if (Card_IsNormalMonster(id) == 0)
        return;
    Ov002_AddToCardList(player, 11, idx);
}
