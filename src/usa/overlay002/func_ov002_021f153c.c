#include "../game/ov002_duel.h"

struct Ov002Self {
    u16 f0;
    u16 b0 : 1;
};

extern int func_ov002_021c1e10(struct Ov002Self *self, int player, int idx);
extern int func_ov002_021c1d64(struct Ov002Self *self, int player, int idx);
extern int func_ov002_021c1fa4(struct Ov002Self *self, int player, int idx, int flag);

int func_ov002_021f153c(struct Ov002Self *self, int player, int idx) {
    Ov002CardWord *slot = &data_ov002_022cf08c.players[player & 1].slots[idx].card;

    if (slot->id == 0) {
        return 0;
    }
    if (player == self->b0) {
        return 0;
    }
    if (func_ov002_021c1e10(self, player, idx) == 0) {
        return 0;
    }
    if (func_ov002_021c1d64(self, player, idx) != 0) {
        return 0;
    }
    return (func_ov002_021c1fa4(self, player, idx, 1) != 0) ? 1 : 0;
}
