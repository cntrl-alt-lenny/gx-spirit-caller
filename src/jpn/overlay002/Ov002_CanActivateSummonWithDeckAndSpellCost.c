typedef unsigned short u16;
struct S { u16 f0; u16 bit0:1; u16 rest:15; };
extern char data_ov002_022cf09c[];
extern int Ov002_CanActivateSpecialSummonWithFreeZone(struct S *effect, int arg);
extern int Ov002_CanActivateDiscardSpellOnce(struct S *self, int arg);
int Ov002_CanActivateSummonWithDeckAndSpellCost(struct S *self, int arg) {
    int v = *(int *)(data_ov002_022cf09c + (self->bit0 & 1) * 0x868);
    if (v == 0) return 0;
    if (Ov002_CanActivateSpecialSummonWithFreeZone(self, arg) == 0) return 0;
    return Ov002_CanActivateDiscardSpellOnce(self, arg);
}
