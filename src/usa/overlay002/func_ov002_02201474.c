#include "../game/ov002_duel.h"

struct F02201564_F2 {
    unsigned short bit0 : 1;
    unsigned short pad  : 5;
    unsigned short tag6 : 6;
    unsigned short rest : 4;
};

struct F02201564_Self {
    unsigned short f0;
    struct F02201564_F2 f2;
    unsigned char pad4[0x10];
    unsigned int f14_lo : 9;
    unsigned int a : 1;
    unsigned int b : 4;
    unsigned int f14_hi : 18;
};

extern int func_ov002_021bcca0(unsigned int bit0, int key);

int func_ov002_02201474(struct F02201564_Self *self, int arg) {
    Ov002Slot *p;
    if (arg != 0) {
        return 0;
    }
    switch (self->f2.tag6) {
    case 0x1f:
    case 0x20:
    case 0x21:
        p = &data_ov002_022cf08c.players[self->a & 1].slots[self->b];
        if (p->card.id == 0) {
            return 0;
        }
        return func_ov002_021bcca0(self->f2.bit0, (unsigned short)((unsigned char)self->a | ((unsigned char)self->b << 8))) != 0;
    default:
        return 0;
    }
}
