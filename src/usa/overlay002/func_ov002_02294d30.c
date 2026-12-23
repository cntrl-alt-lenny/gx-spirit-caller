#include "../game/ov002_duel.h"

struct F02294e40_F2 {
    unsigned short bit0 : 1;
    unsigned short pad  : 5;
    unsigned short tag6 : 6;
    unsigned short rest : 4;
};

struct F02294e40_Self {
    unsigned short f0;
    struct F02294e40_F2 f2;
};

extern int func_ov002_021c3a04(unsigned int a, int b);
extern int func_ov002_021bce20(int a);

int func_ov002_02294d30(struct F02294e40_Self *self) {
    if (data_ov002_022cf08c.players[(1 - self->f2.bit0) & 1].lifePoints <= 0x960) return 1;
    if (func_ov002_021c3a04(self->f2.bit0, 0x1894) != 0) return 1;
    return func_ov002_021bce20(1 - self->f2.bit0) > 0;
}
