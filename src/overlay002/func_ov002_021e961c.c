/* func_ov002_021e961c: idx + card.id guards, reject if func_ov002_021c1e44 holds,
 * then report whether func_ov002_021c2084(...,0) holds. */
#include "game/ov002_duel.h"

extern int func_ov002_021c1e44(void *self, int player, int idx);
extern int func_ov002_021c2084(void *self, int player, int idx, int d);
int func_ov002_021e961c(void *self, int player, int idx) {
    Ov002Slot *sr;
    if (idx >= 5)
        return 0;
    sr = &data_ov002_022cf16c.players[player & 1].slots[idx];
    if (sr->card.id == 0)
        return 0;
    if (func_ov002_021c1e44(self, player, idx) != 0)
        return 0;
    return func_ov002_021c2084(self, player, idx, 0) != 0;
}
