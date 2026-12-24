/* Ov002_CanActivateBurialFromADifferentDimension: guard on Ov002_GoesToGraveByOwnerAndKind(bit0,
 * 1); else
 * tail func_021ff500(self, arg). */
typedef unsigned short u16;
struct S0220e0cc { u16 f0; u16 bit0:1; u16 rest:15; };
extern int Ov002_GoesToGraveByOwnerAndKind(int bit0, int k);
extern int func_ov002_021ff500(struct S0220e0cc *self, int arg);
int Ov002_CanActivateBurialFromADifferentDimension(struct S0220e0cc *self, int arg) {
    if (Ov002_GoesToGraveByOwnerAndKind(self->bit0, 1) == 0) return 0;
    return func_ov002_021ff500(self, arg);
}
