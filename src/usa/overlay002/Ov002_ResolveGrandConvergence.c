#include "ov002_core.h"

extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
extern int Ov002_DealEffectDamage(void *self, int a, int b);
extern int func_ov002_02257668(void *self, void *fn);
extern int Ov002_DestroySlots(void *self, int val);
extern int func_ov002_021e952c(void *self, int player, int idx);

int Ov002_ResolveGrandConvergence(struct Ov002Self *self)
{
    func_ov002_021e2a4c();
    Ov002_DealEffectDamage(self, 1 - self->b0, 0x12c);
    Ov002_DestroySlots(self, func_ov002_02257668(self, (void *)func_ov002_021e952c));
    func_ov002_021e2b6c();
    return 0;
}
