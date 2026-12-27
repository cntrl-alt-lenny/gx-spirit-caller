#include "ov002_core.h"

extern int Ov002_IsTargetStillThere(void *self, int idx, int out);
extern int func_ov002_021d5a08(struct Ov002Self *arg0, int arg1, int arg2,
                               u16 arg3, unsigned short arg4, unsigned short arg5);

int Ov002_ResolveMaskOfWeakness(struct Ov002Self *self) {
    if (Ov002_IsTargetStillThere(self, 0, 0) == 0) goto done;
    {
        unsigned int packed = Ov002_GetTargetSlot((struct node *)self, 0);
        int lo = packed & 0xff;
        int hi = ((unsigned short)packed >> 8) & 0xff;
        u16 val = *(u16 *)((char *)data_ov002_022cf1a4 + (lo & 1) * 0x868 + hi * 20);
        if (val == 0) goto done;
        func_ov002_021d5a08(self, lo, hi, self->f0, 2, 700);
    }
done:
    return 0;
}
