#include "ov002_core.h"

extern void func_ov002_021e2b3c(void);
extern void func_ov002_021e2c5c(void);
extern int Ov002_DealEffectDamage(void *card, int side, int amount);
extern int Ov002_GetSlotMaskWhere(void *effect, void *test);
extern int Ov002_DestroySlots(void *self, int val);
extern int Ov002_FitsSlotDestroyAllMonsters(void *effect, int player, int slot);

int Ov002_ResolveGrandConvergence(struct Ov002Self *self)
{
    func_ov002_021e2b3c();
    Ov002_DealEffectDamage(self, 1 - self->b0, 0x12c);
    Ov002_DestroySlots(self, Ov002_GetSlotMaskWhere(self, (void *)Ov002_FitsSlotDestroyAllMonsters));
    func_ov002_021e2c5c();
    return 0;
}
