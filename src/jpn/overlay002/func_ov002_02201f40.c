#include "../game/ov002_duel.h"

struct Self { unsigned short f0; unsigned short side : 1; };

extern int func_ov002_021ff1c8(int unused_a, int b);
extern int func_ov002_021ca1d8(int a);
extern int func_ov002_021c9d10(int arg);
int func_ov002_02201f40(struct Self *self, int unused1) {
    if (data_ov002_022cf08c.turnPlayer == self->side) return 0;
    if (data_ov002_022cf08c.phase != 3) return 0;
    if (func_ov002_021ff1c8((int)self, self->side) < 2) return 0;
    if (data_ov002_022cf08c.players[self->side & 1].deckCount < 2) return 0;
    if (func_ov002_021ca1d8(self->side) == 0) return 0;
    return func_ov002_021c9d10(self->side) != 0;
}
