#include "ov002_core.h"

typedef unsigned short u16;

int Ov002_CanActivateDarkSpiritOfTheSilent(struct Ov002Self *self) {
    u16 s2 = *(u16 *)((char *)self + 2);
    unsigned int field6 = ((unsigned int)(s2 << 20)) >> 26;
    if (field6 != 0x12 && field6 != 0x13)
        return 0;

    if (*(int *)(gOv002_Battle + 0) != (1 - self->b0))
        return 0;

    if (func_ov002_021c1e10(self, *(int *)(gOv002_Battle + 0), *(int *)(gOv002_Battle + 0x1c)) == 0)
        return 0;

    if (func_ov002_021c1d64(self, *(int *)(gOv002_Battle + 0), *(int *)(gOv002_Battle + 0x1c)) == 0)
        return 1;
    return 0;
}
