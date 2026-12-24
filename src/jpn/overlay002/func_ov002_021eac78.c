#include "../game/ov002_duel.h"
#include "ov002_core.h"

extern int Card_IsToken(u32 id);

int func_ov002_021eac78(struct Ov002Self *self, unsigned player, int idx) {
    Ov002Slot *w = &data_ov002_022cf08c.players[player & 1].slots[idx];
    u32 n = w->card.id;

    if (idx >= 5) {
        return 0;
    }
    if (n == 0) {
        return 0;
    }
    if (data_ov002_022cf08c.players[player & 1].slots[idx].active == 0) {
        return 0;
    }
    if (Card_IsToken(n) != 0) {
        return 0;
    }
    if (func_ov002_021c1e10(self, player, idx) == 0) {
        return 0;
    }
    return func_ov002_021c1d64(self, player, idx) == 0;
}
