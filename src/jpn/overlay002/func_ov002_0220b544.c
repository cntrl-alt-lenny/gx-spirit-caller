#include "../game/ov002_duel.h"

typedef struct {
    unsigned short f0;
    unsigned short b0   : 1;
    unsigned short _pad : 15;
} S0220b634;

extern int func_ov002_021c2d54(int player, int arg1);
extern int func_ov002_021ca5b8(int arg0, int arg1);
extern int func_ov002_02253600(int a, unsigned short b, int c);

int func_ov002_0220b544(S0220b634 *self, int arg1) {
    if (arg1 != 0) {
        return 0;
    }
    if (data_ov002_022cf08c.turnPlayer != self->b0) {
        return 0;
    }
    if (data_ov002_022cf08c.phase != 2 && data_ov002_022cf08c.phase != 4) {
        return 0;
    }
    if (func_ov002_021c2d54(self->b0, self->f0) < 0) {
        return 0;
    }
    if (func_ov002_021ca5b8(self->b0, self->b0) == 0) {
        return 0;
    }
    return func_ov002_02253600(self->b0, self->f0, 0) >= 2;
}
