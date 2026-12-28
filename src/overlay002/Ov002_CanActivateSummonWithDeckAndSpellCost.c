#include "game/ov002_effect.h"

/* Ov002_CanActivateSummonWithDeckAndSpellCost: C-39f self-preserved — table[bit0]==0 ? 0 :
 * helper1(self,arg,v)==0 ? 0 : helper2(self,arg). */
typedef unsigned short u16;
extern char gOv002_Duel_DeckCount[];
extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect, Ov002Effect *unusedContext);
extern int Ov002_CanActivateDiscardSpellOnce(Ov002Effect *self, Ov002Effect *arg);
int Ov002_CanActivateSummonWithDeckAndSpellCost(Ov002Effect *self, Ov002Effect *arg) {
    int v = *(int *)(gOv002_Duel_DeckCount + (self->player & 1) * 0x868);
    if (v == 0) return 0;
    if (Ov002_CanActivateSpecialSummonWithFreeZone(self, arg) == 0) return 0;
    return Ov002_CanActivateDiscardSpellOnce(self, arg);
}
