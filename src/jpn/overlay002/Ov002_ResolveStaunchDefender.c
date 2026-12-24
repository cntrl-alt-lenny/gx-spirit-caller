#include <nitro/types.h>

typedef struct {
    u16 f_0;
    u16 f_2;
} Self02228fac;

extern int  Ov002_IsTargetStillThere(void *self, int flag, int *outPtr);
extern u16  Ov002_GetTargetSlot(void *self, int idx);
extern int  func_ov002_02257564(void *self, int a, int b);
extern void Ov002_QueueAddSlotEffect(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern void Ov002_AddPlayerEffect(int a0, int a1, int a2, int a3);

#define BIT0(x) (((unsigned)((x) << 31)) >> 31)

int Ov002_ResolveStaunchDefender(Self02228fac *self) {
    int lo, hi;
    unsigned short v16;
    int r;

    if (!Ov002_IsTargetStillThere(self, 0, 0)) {
        goto ret0;
    }

    r = Ov002_GetTargetSlot(self, 0);
    lo = r & 0xff;
    v16 = (unsigned short)r;
    hi = (v16 >> 8) & 0xff;

    if (!func_ov002_02257564(self, lo, hi)) {
        goto ret0;
    }

    Ov002_QueueAddSlotEffect(lo, hi, self->f_0, 2, 0);
    Ov002_AddPlayerEffect(1 - BIT0(self->f_2), self->f_0, 1, 0);
ret0:
    return 0;
}
