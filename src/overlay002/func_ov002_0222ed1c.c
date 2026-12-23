#include "game/ov002_duel.h"

extern int func_ov002_022101c4(void *self, int a1);

struct S {
    unsigned short a;
    unsigned short side : 1;
    unsigned short idx : 5;
    unsigned short pad : 10;
    unsigned short pad2 : 6;
    unsigned short key : 9;
    unsigned short pad3 : 1;
};

int func_ov002_0222ed1c(struct S *self, int a1) {
    Ov002CardWord *w = &data_ov002_022cf16c.players[self->side & 1].slots[self->idx].card;

    if (self->key != w->index * 2 + w->player) {
        return 0;
    }
    if (data_ov002_022cf16c.players[self->side & 1].slots[self->idx].active == 0) {
        return 0;
    }
    return func_ov002_022101c4(self, a1);
}
