#include "../game/ov002_duel.h"

struct Self {
    unsigned short f0;
    unsigned short owner : 1;
    unsigned short : 15;
    unsigned short : 6;
    unsigned short value : 9;
    unsigned short : 1;
};
extern int func_ov002_021bc7e8(int owner, int player, int idx);

int func_ov002_021f1080(struct Self *self, int player, int idx) {
    Ov002CardWord *slot;
    if (func_ov002_021bc7e8(self->owner, player, idx) == 0)
        return 0;
    slot = &data_ov002_022cf08c.players[player & 1].slots[idx].card;
    return self->value != slot->index * 2 + slot->player;
}
