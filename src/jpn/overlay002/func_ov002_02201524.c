#include "../game/ov002_duel.h"

struct Self { unsigned short id; unsigned short b0 : 1; unsigned short rest : 15; };

extern int func_ov002_021ff2cc(struct Self *p, int unused1);
extern int func_ov002_021b3dec(int a, int b, int c);

int func_ov002_02201524(struct Self *self, int arg) {
    if (arg != 0)
        return 0;
    if (data_ov002_022cf08c.turnPlayer != self->b0)
        return 0;
    if (data_ov002_022cf08c.flags & 1)
        return 0;
    if (func_ov002_021ff2cc(self, arg) == 0)
        return 0;
    if (!(((data_ov002_022cf08c.players[self->b0 & 1].slots[11].flags >> 25) & 0x7f) & 1))
        return 0;
    if (func_ov002_021b3dec(self->b0, 0xb, self->id) != 0)
        return 1;
    return 0;
}
