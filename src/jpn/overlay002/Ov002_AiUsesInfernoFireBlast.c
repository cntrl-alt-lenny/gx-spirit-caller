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

extern int Ov002_CountInHand(unsigned int a, int b);
extern int Ov002_CountSpellsAndTraps(int a);

int Ov002_AiUsesInfernoFireBlast(struct F02294e40_Self *self) {
    if (data_ov002_022cf08c.players[(1 - self->f2.bit0) & 1].lifePoints <= 0x960) return 1;
    if (Ov002_CountInHand(self->f2.bit0, 0x1894) != 0) return 1;
    return Ov002_CountSpellsAndTraps(1 - self->f2.bit0) > 0;
}
