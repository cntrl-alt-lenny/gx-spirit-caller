#include "../game/ov002_duel.h"

struct F2 {
    unsigned short bit0 : 1;
    unsigned short rest : 15;
};

struct F4 {
    unsigned short pad : 6;
    unsigned short field9 : 9;
    unsigned short rest : 1;
};

struct Self {
    unsigned short f0;
    struct F2 f2;
    struct F4 f4;
};

extern int func_ov002_021b98d4(unsigned int bit, unsigned int f4);
extern int func_ov002_021b3ef8(int a, int b, int c, int d);

int func_ov002_0220523c(struct Self *self) {
    int idx = func_ov002_021b98d4(self->f2.bit0, self->f4.field9);
    unsigned int side;
    if (idx < 0)
        return 0;
    side = self->f2.bit0;
    if (!data_ov002_022cf08c.players[side & 1].grave[idx].unk17)
        return 0;
    if (func_ov002_021b3ef8(side, 0xb, self->f0, self->f4.field9) != 0)
        return 0;
    return data_ov002_022cf08c.players[(1 - self->f2.bit0) & 1].handCount != 0;
}
