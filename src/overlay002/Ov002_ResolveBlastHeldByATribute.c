/* Ov002_ResolveBlastHeldByATribute: tick 021e2b3c; r=Ov002_GetFittingSlots(self); if
 * Ov002_DestroySlots(self,r)
 * call Ov002_DealEffectDamage(self, 1-bit0 of self->f2, 1000); tick 021e2c5c. Returns 0. */
typedef unsigned short u16;
extern void func_ov002_021e2b3c(void);
extern void func_ov002_021e2c5c(void);
extern int  Ov002_GetFittingSlots(void *effect);
extern int  Ov002_DestroySlots(void *self, int n);
extern int Ov002_DealEffectDamage(void *card, int side, int amount);

struct Self22624 { u16 _0; u16 b0:1; u16 :15; };

int Ov002_ResolveBlastHeldByATribute(struct Self22624 *self) {
    int r;
    func_ov002_021e2b3c();
    r = Ov002_GetFittingSlots(self);
    if (Ov002_DestroySlots(self, r) != 0) {
        Ov002_DealEffectDamage(self, 1 - self->b0, 0x3e8);
    }
    func_ov002_021e2c5c();
    return 0;
}
