#include "ov002_core.h"

struct Ov002Ef028Self {
    unsigned short f_0;
    char _pad2[0xc - 2];
    unsigned short f_c;
};

extern int Ov002_CanChangeControl(int self, int idx, int id);
extern int Ov002_FitsSlotOpposingFaceUpMonsterTarget(struct Ov002Self *effect, int player,
        int slot);

int Ov002_FitsSlotEnemyController(struct Ov002Ef028Self *self, int arg1, int arg2) {
    int result;

    if (self->f_c == 2) {
        result = Ov002_CanChangeControl(arg1, arg2, self->f_0);
        if (result == 0)
            return 0;
        result = func_ov002_021c1d64((struct Ov002Self *)self, arg1, arg2);
        if (result != 0)
            return 0;
    }
    return Ov002_FitsSlotOpposingFaceUpMonsterTarget((struct Ov002Self *)self, arg1, arg2);
}
