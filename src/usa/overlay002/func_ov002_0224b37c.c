/* func_ov002_0224b37c: if player's cf09c list is non-empty, post a kind-13
 * entry to the Ov002_AddToCardList list sink. */
#include "ov002_core.h"
void func_ov002_0224b37c(int player, int unused1, int unused2) {
    if (*(int *)((char *)data_ov002_022cf09c + (player & 1) * 0x868) == 0)
        return;
    Ov002_AddToCardList(player, 13, 0);
}
