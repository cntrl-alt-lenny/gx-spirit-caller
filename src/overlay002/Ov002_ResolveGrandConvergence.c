#include "ov002_core.h"

extern void func_ov002_021e2b3c(void);
extern void func_ov002_021e2c5c(void);
extern int Ov002_DealEffectDamage(void *self, int a, int b);
extern int func_ov002_02257750(void *self, void *fn);
extern int Ov002_DestroySlots(void *self, int val);
extern int func_ov002_021e961c(void *self, int player, int idx);

int Ov002_ResolveGrandConvergence(struct Ov002Self *self)
{
    func_ov002_021e2b3c();
    Ov002_DealEffectDamage(self, 1 - self->b0, 0x12c);
    Ov002_DestroySlots(self, func_ov002_02257750(self, (void *)func_ov002_021e961c));
    func_ov002_021e2c5c();
    return 0;
}
