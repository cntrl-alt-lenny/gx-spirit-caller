/* Check where the card goes before calling Ov002_CanActivateWithListableCard. */
typedef unsigned short u16;
struct S0220e0cc { u16 f0; u16 bit0:1; u16 rest:15; };
extern int Ov002_GoesToGraveByOwnerAndKind(int bit0, int k);
struct Ov002Effect;
extern int Ov002_CanActivateWithListableCard(struct S0220e0cc *effect, struct Ov002Effect *arg);
int Ov002_CanActivateBurialFromADifferentDimension(struct S0220e0cc *self, struct Ov002Effect *arg) {
    if (Ov002_GoesToGraveByOwnerAndKind(self->bit0, 1) == 0) return 0;
    return Ov002_CanActivateWithListableCard(self, arg);
}
