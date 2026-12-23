#include "../game/ov002_duel.h"

struct node {
    u16 kind;
    u16 owner:1; u16 slot:5; u16 rest:10;
    u16 low:6; u16 serial:9; u16 top:1;
};

extern int func_ov002_021b3538(int player, int idx);

static inline int CardSerial(Ov002Slot *p) {
    return p->card.index * 2 + p->card.player;
}

int func_ov002_02203d3c(struct node *self) {
    if (self->serial != CardSerial(&data_ov002_022cf08c.players[self->owner & 1].slots[self->slot]))
        return 0;
    return func_ov002_021b3538(self->owner, self->slot) != 0xffff;
}
