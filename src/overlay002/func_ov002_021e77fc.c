/* func_ov002_021e77fc: slot accessor wrapper (Cluster A). Guards on
 * the opponent check (player must differ from self->b0), idx range, and the
 * slot's card.id, then forwards (self, player, idx) to func_ov002_021c1ef0.
 * Canonical brief-282 signature: forwarding the args keeps them in r0-r2 so
 * the row temp colours r2+ (gotcha 26); card.id is a 13-bit bitfield (gotcha 25). */
#include "game/ov002_duel.h"

struct self_t { char _pad[2]; unsigned short b0 : 1; unsigned short _r : 15; };

extern int func_ov002_021c1ef0(struct self_t *self, int player, int idx);

int func_ov002_021e77fc(struct self_t *self, int player, int idx) {
    Ov002Slot *sr;
    if (player == self->b0)
        return 0;
    if (idx >= 5)
        return 0;
    sr = &data_ov002_022cf16c.players[player & 1].slots[idx];
    if (sr->card.id == 0)
        return 0;
    return func_ov002_021c1ef0(self, player, idx) != 0;
}
