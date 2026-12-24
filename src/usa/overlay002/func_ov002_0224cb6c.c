/* func_ov002_0224cb6c: opponent variant of func_ov002_0224b37c — guard and
 * post against the other player (1 - player). */
#include "ov002_core.h"
void func_ov002_0224cb6c(int player, int unused1, int unused2) {
    int opp = 1 - player;
    if (*(int *)((char *)data_ov002_022cf09c + (opp & 1) * 0x868) == 0)
        return;
    Ov002_AddToCardList(opp, 13, 0);
}
