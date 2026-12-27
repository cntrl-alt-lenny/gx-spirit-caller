/* On the opponent's turn in phase 3, kind 14 checks the player against bit 21. */
#include "ov002_core.h"

struct Ov002SelfKind {
    unsigned short f_0;
    unsigned short b0 : 1;
    unsigned short _pad1 : 5;
    unsigned short kind : 6;
    unsigned short _pad2 : 4;
    char _pad3[16];
    int f_14;
};

int Ov002_CanActivateKuriboh(struct Ov002SelfKind *self, int arg1) {
    int b0;
    if (arg1 != 0) {
        return 0;
    }
    b0 = self->b0;
    if (D016C->f_cec == b0) {
        return 0;
    }
    if (D016C->f_cf8 != 3) {
        return 0;
    }
    if (self->kind == 0xe) {
        return b0 == (int)((unsigned)(self->f_14 << 10) >> 31);
    }
    return 0;
}
