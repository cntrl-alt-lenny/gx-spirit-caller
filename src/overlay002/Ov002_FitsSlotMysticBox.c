#include "game/ov002_duel.h"
#include "ov002_core.h"

extern int Ov002_CanChangeControl(int player, int idx, int id);

int Ov002_FitsSlotMysticBox(struct Ov002Self *self, int player, int idx) {
    Ov002Slot *row;
    if (idx >= 5) return 0;
    row = &data_ov002_022cf16c.players[player & 1].slots[idx];
    if (row->card.id == 0) return 0;
    if (func_ov002_021c1ef0(self, player, idx) == 0) return 0;
    if (player == self->b0) {
        if (Ov002_CanChangeControl(player, idx, self->f0) == 0) return 0;
    } else {
        if (func_ov002_021c2084(self, player, idx, 1) == 0) return 0;
    }
    return 1;
}
