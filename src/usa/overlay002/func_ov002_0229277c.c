#include "../game/ov002_duel.h"

typedef struct { u16 f0; u16 b0 : 1; } Self0229288c;

extern int func_ov002_022926c0(Self0229288c *self, int arg);

int func_ov002_0229277c(Self0229288c *self, int arg) {
    Ov002Player *row = &data_ov002_022cf08c.players[self->b0 & 1];
    if (row->slots[10].card.id == 0x10f4) return 1;
    return func_ov002_022926c0(self, arg);
}
