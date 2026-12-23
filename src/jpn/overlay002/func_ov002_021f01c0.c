#include "../game/ov002_duel.h"

extern int func_0202e2a4(int id);
extern int func_ov002_021b8fc8(int a, int b);
extern int func_ov002_021bc7e8(int a, int b, int c);

struct Self {
    unsigned short f0;
    unsigned short side : 1;
};

int func_ov002_021f01c0(struct Self *self, int player, int idx) {
    if (func_0202e2a4(data_ov002_022cf08c.players[player & 1].slots[idx].card.id) != 0)
        return 0;
    if (func_ov002_021b8fc8(player, idx) == 0)
        return 0;
    if (func_ov002_021bc7e8(self->side, player, idx) != 0) {
        if (self->side == player || data_ov002_022cf08c.players[player & 1].slots[idx].active != 0)
            return 1;
    }
    return 0;
}
