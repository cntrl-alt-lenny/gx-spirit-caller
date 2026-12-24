#include "ov002_core.h"

extern int Ov002_CountMonsters(int player);
extern int func_ov002_02294828(struct Ov002Self *self, int arg1);

int Ov002_AiUsesReturnFromTheDifferentDimension(struct Ov002Self *self, int arg1) {
    int rawB0 = self->b0;
    int b0 = rawB0 & 1;
    int row0 = *(int *)((char *)data_ov002_022cf08c + b0 * 0x868);
    if (row0 >= 0x1770) {
        return 0;
    }
    if (Ov002_CountMonsters(1 - rawB0) != 0) {
        return 0;
    }
    return func_ov002_02294828(self, arg1);
}
