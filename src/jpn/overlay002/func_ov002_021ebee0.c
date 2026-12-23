#include "../game/ov002_duel.h"
#include "ov002_core.h"

int func_ov002_021ebee0(struct Ov002Self *self, unsigned player, int idx) {
    Ov002Slot *w;

    if (idx >= 5) {
        return 0;
    }
    w = &data_ov002_022cf08c.players[player & 1].slots[idx];
    if (w->card.id == 0) {
        return 0;
    }
    if (data_ov002_022cf08c.players[player & 1].slots[idx].active == 0) {
        return 0;
    }
    if (func_ov002_021c1d64(self, player, idx) != 0) {
        return 0;
    }
    if (func_ov002_021c1e10(self, player, idx) == 0) {
        return 0;
    }
    return func_ov002_021c1fa4(self, player, idx, 1) != 0;
}
