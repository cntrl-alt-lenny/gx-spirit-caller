#include "ov002_core.h"

extern int Ov002_FindInExtraDeckById(int player, int arg1);
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern void func_ov002_0227acc8(int side, void *p, int c, int d);

int func_ov002_02230f04(struct Ov002Self *self) {
    int r4;

    r4 = Ov002_FindInExtraDeckById(self->b0, *(unsigned short *)((char *)self + 8));
    if (((int (*)(int, int))Ov002_CanSpecialSummon)(self->b0, *(unsigned short *)((char *)self + 2)) == 0)
        return 0;
    if (Ov002_CountFreeMonsterZones(self->b0) == 0)
        return 0;
    if (r4 >= 0) {
        func_ov002_0227acc8(self->b0,
            (char *)data_ov002_022cf08c + (self->b0 & 1) * 0x868 + 0x3a0 + r4 * 4,
            1, 0);
    }
    return 0;
}
