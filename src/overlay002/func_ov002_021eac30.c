/* func_ov002_021eac30: slot accessor wrapper — guard idx, guard the slot's card.id,
 * forward (self,player,idx) to func_ov002_021c1ef0. */
#include "game/ov002_duel.h"

extern int func_ov002_021c1ef0(void *self, int player, int idx);
int func_ov002_021eac30(void *self, int player, int idx) {
    Ov002Slot *sr;
    if (idx >= 5)
        return 0;
    sr = &data_ov002_022cf16c.players[player & 1].slots[idx];
    if (sr->card.id == 0)
        return 0;
    return func_ov002_021c1ef0(self, player, idx) != 0;
}
