#include "../game/ov002_duel.h"

struct Self { u16 f0; u16 b0 : 1; u16 idx : 5; u16 rest : 10; };

extern int func_ov002_02259e8c(int x);
extern int func_ov002_0227d570(int x, int y);

int func_ov002_02291f4c(struct Self *self) {
    if (func_ov002_02259e8c(self->b0) == 0) return 0;
    {
        int a = self->b0;
        int i = self->idx;
        if (data_ov002_022cf08c.players[a & 1].slots[i].value != 0) return 0;
        return func_ov002_0227d570(a, 0) >= 0;
    }
}
