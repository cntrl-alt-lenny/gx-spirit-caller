/* Ov002_CanActivateSummonWithDeckAndSpellCost: C-39f self-preserved — table[bit0]==0 ? 0 :
 * helper1(self,arg,v)==0 ? 0 : helper2(self,arg). */
typedef unsigned short u16;
struct S { u16 f0; u16 bit0:1; u16 rest:15; };
extern char gOv002_Duel_DeckCount[];
struct Ov002Effect;
extern int Ov002_CanActivateSpecialSummonWithFreeZone(struct Ov002Effect *effect, struct Ov002Effect *unusedContext);
extern int Ov002_CanActivateDiscardSpellOnce(struct S *self, struct Ov002Effect *arg);
int Ov002_CanActivateSummonWithDeckAndSpellCost(struct S *self, struct Ov002Effect *arg) {
    int v = *(int *)(gOv002_Duel_DeckCount + (self->bit0 & 1) * 0x868);
    if (v == 0) return 0;
    if (Ov002_CanActivateSpecialSummonWithFreeZone((struct Ov002Effect *)self, arg) == 0) return 0;
    return Ov002_CanActivateDiscardSpellOnce(self, arg);
}
