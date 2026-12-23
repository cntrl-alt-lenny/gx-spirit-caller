#include "../game/ov002_duel.h"

struct Obj {
    unsigned short pad0;
    unsigned short player : 1;
    unsigned short pad2 : 15;
    unsigned short pad4 : 6;
    unsigned short value : 9;
    unsigned short pad5 : 1;
};

int func_ov002_021f1ef8(struct Obj *self, int player, int idx)
{
    if (player == self->player && idx == 10)
        return 0;
    if (data_ov002_022cf08c.players[player & 1].slots[idx].card.id == 0)
        return 0;
    return self->value != data_ov002_022cf08c.players[player & 1].slots[idx].card.player + (data_ov002_022cf08c.players[player & 1].slots[idx].card.index << 1);
}
