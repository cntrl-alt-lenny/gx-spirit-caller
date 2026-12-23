/* func_ov002_021e770c: slot accessor wrapper (Cluster A). Guards on the opponent check (player must
 * differ from self->b0), idx range, and the slot's card.id, then forwards (self, player, idx) to
 * func_ov002_021c1e10.
 */
#include "../game/ov002_duel.h"

struct self_t { char _pad[2]; unsigned short b0 : 1; unsigned short _r : 15; };

extern int func_ov002_021c1e10(struct self_t *self, int player, int idx);

int func_ov002_021e770c(struct self_t *self, int player, int idx) {
    Ov002Slot *sr;
    if (player == self->b0)
        return 0;
    if (idx >= 5)
        return 0;
    sr = &data_ov002_022cf08c.players[player & 1].slots[idx];
    if (sr->card.id == 0)
        return 0;
    return func_ov002_021c1e10(self, player, idx) != 0;
}
