#include "../game/ov002_duel.h"

struct Event {
    u16 id;
    u16 player : 1;
    u16 idx : 5;
    u16 rest : 10;
    u16 pad : 6;
    u16 value : 9;
    u16 pad3 : 1;
};

extern int func_ov002_0222187c(void *self, struct Event *event);

int func_ov002_02221d4c(struct Event *self, struct Event *event) {
    int player = self->player;
    int idx = self->idx;
    Ov002CardWord *w = &data_ov002_022cf08c.players[player & 1].slots[idx].card;

    if (self->value != w->index * 2 + w->player) {
        return 0;
    }
    if (data_ov002_022cf08c.players[player & 1].slots[idx].active == 0) {
        return 0;
    }
    return func_ov002_0222187c(self, event);
}
