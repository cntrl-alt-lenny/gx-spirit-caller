#include "ov002_core.h"

extern int Ov002_IsTargetStillThere(void *self, int a, int *out);
extern int func_ov002_02257564(void *self, int a, int b);
extern void func_ov002_021e2a4c(void);
extern int Ov002_TryDestroySlot(void *self, int a, int b);
extern void Ov002_QueueGainLifePoints(int a, int b);
extern void func_ov002_021e2b6c(void);

int Ov002_ResolveSoulTaker(struct Ov002Self *self) {
    int local;
    if (Ov002_IsTargetStillThere(self, 0, &local) == 0) goto done;
    {
        int lo = local & 0xff;
        int hi = ((unsigned short)local >> 8) & 0xff;
        if (func_ov002_02257564(self, lo, hi) == 0) goto done;
        func_ov002_021e2a4c();
        if (Ov002_TryDestroySlot(self, lo, hi) != 0) {
            Ov002_QueueGainLifePoints(1 - self->b0, 1000);
        }
        func_ov002_021e2b6c();
    }
done:
    return 0;
}
