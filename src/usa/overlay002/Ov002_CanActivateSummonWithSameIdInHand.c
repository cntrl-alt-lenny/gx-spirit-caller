/* Require a copy in hand before checking for a free summon zone. */
typedef unsigned short u16;
struct S0220ae74 { u16 f0; u16 bit0:1; u16 rest:15; };
extern int Ov002_CountInHand(int bit0, u16 f0);
extern int Ov002_CanActivateSpecialSummonWithFreeZone(struct S0220ae74 *effect, int arg);
int Ov002_CanActivateSummonWithSameIdInHand(struct S0220ae74 *self, int arg) {
    if (Ov002_CountInHand(self->bit0, self->f0) == 0) return 0;
    return Ov002_CanActivateSpecialSummonWithFreeZone(self, arg);
}
