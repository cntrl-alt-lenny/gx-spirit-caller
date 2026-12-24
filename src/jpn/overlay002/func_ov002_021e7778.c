#include "../game/ov002_duel.h"
#include "ov002_core.h"

extern int Ov002_CanChangeControl(int player, int idx, int id);

int func_ov002_021e7778(struct Ov002Self *self, int player, int idx) {
    Ov002Slot *row;
    if (player == self->b0) return 0;
    if (idx >= 5) return 0;
    row = &data_ov002_022cf08c.players[player & 1].slots[idx];
    if (row->card.id == 0) return 0;
    if (func_ov002_021c1e10(self, player, idx) == 0) return 0;
    if (Ov002_CanChangeControl(player, idx, self->f0) == 0) return 0;
    return func_ov002_021c1d64(self, player, idx) == 0;
}
