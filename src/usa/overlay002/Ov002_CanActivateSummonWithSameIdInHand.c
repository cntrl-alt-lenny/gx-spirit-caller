/* Require a copy in hand before checking for a free summon zone. */
typedef unsigned short u16;
struct S0220ae74 { u16 f0; u16 bit0:1; u16 rest:15; };
extern int Ov002_CountInHand(int player, int cardId);
struct Ov002Effect;
extern int Ov002_CanActivateSpecialSummonWithFreeZone(struct Ov002Effect *effect, struct Ov002Effect *unusedContext);
int Ov002_CanActivateSummonWithSameIdInHand(struct S0220ae74 *self, struct Ov002Effect *arg) {
    if (Ov002_CountInHand(self->bit0, self->f0) == 0) return 0;
    return Ov002_CanActivateSpecialSummonWithFreeZone((struct Ov002Effect *)self, arg);
}
