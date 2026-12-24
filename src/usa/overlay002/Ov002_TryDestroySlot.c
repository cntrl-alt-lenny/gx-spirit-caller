#include "ov002_core.h"

extern int Ov002_DestroySlots(void *self, int mask);

int Ov002_TryDestroySlot(struct Ov002Self *self, int player, int idx)
{
    int mask;

    if (func_ov002_021c1fa4(self, player, idx, 1) == 0)
        goto ret0;
    mask = 1 << (idx + player * 16);
    return (Ov002_DestroySlots(self, mask) & mask) != 0;
ret0:
    return 0;
}
