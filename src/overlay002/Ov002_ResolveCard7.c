/* Ov002_ResolveCard7: if f12_13==2, tail-call Ov002_ResolveLifePointChanges(self,
 * arg1) (arg1 passed through unused otherwise). If f4.bit2!=0 return 0. If
 * Ov002_CountFaceUpCardsOfExcept(bit0,f0,f1_5)>=2, fire Ov002_DrawCards(bit0,3)
 * then Ov002_DestroySlots(self, Ov002_GetFittingSlots(self)). Always
 * returns 0 past the first two guards. */
typedef unsigned short u16;
struct S0222d644F2 { u16 bit0 : 1; u16 f1_5 : 5; u16 pad6_11 : 6; u16 f12_13 : 2; u16 pad14 : 2; };
struct S0222d644F4 { u16 pad0_1 : 2; u16 bit2 : 1; u16 pad3_15 : 13; };
struct S0222d644 { u16 f0; struct S0222d644F2 f2; struct S0222d644F4 f4; };

extern int Ov002_ResolveLifePointChanges(struct S0222d644 *effect, int arg1);
extern int Ov002_CountFaceUpCardsOfExcept(int player, int want, int exclude);
extern int Ov002_DrawCards(int player, int count);
extern int Ov002_GetFittingSlots(void *effect);
extern int Ov002_DestroySlots(void *self, int mask);

int Ov002_ResolveCard7(struct S0222d644 *self, int arg1) {
    if (self->f2.f12_13 == 2)
        return Ov002_ResolveLifePointChanges(self, arg1);
    if (self->f4.bit2 != 0)
        return 0;
    if (Ov002_CountFaceUpCardsOfExcept(self->f2.bit0, self->f0, self->f2.f1_5) >= 2) {
        Ov002_DrawCards(self->f2.bit0, 3);
        Ov002_DestroySlots(self, Ov002_GetFittingSlots(self));
    }
    return 0;
}
