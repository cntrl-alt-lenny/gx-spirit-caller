/* func_ov002_021f0954: slot wrapper — card.id / opponent / idx guards, require
 * func_ov002_021c1ef0, then report func_ov002_021c1e44 clear. */
#include "game/ov002_duel.h"

struct self_t { char _pad[2]; unsigned short b0 : 1; unsigned short _r : 15; };

extern int func_ov002_021c1ef0(struct self_t *self, int player, int idx);
extern int func_ov002_021c1e44(struct self_t *self, int player, int idx);
int func_ov002_021f0954(struct self_t *self, int player, int idx) {
    Ov002Slot *sr = &data_ov002_022cf16c.players[player & 1].slots[idx];
    if (sr->card.id == 0)
        return 0;
    if (player != self->b0)
        return 0;
    if (idx >= 5)
        return 0;
    if (func_ov002_021c1ef0(self, player, idx) == 0)
        return 0;
    return func_ov002_021c1e44(self, player, idx) == 0;
}
