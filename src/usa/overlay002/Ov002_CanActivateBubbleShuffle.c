#include "../game/ov002_duel.h"

struct S { u16 id; u16 side:1; u16 rest:15; };

extern int Ov002_CountFittingSlotsOf(int effect, int player);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_CountListableCards(int player, int card, int filter);
int Ov002_CanActivateBubbleShuffle(struct S *self) {
 unsigned i;
 if (Ov002_CountFittingSlotsOf((int)self, 1-self->side)==0) return 0;
 if (Ov002_CountFittingSlotsOf((int)self, self->side)==0) return 0;
 if (Ov002_CountActiveCards(0x13f2)!=0) return 0;
 if (Ov002_CanSpecialSummon(self->side)==0) return 0;
 i=0;
 if (i<data_ov002_022cf08c.players[self->side&1].handCount) {
 do {
  if(Ov002_CountListableCards(self->side,self->id,i)!=0) return 2;
  i++;
 } while(i<data_ov002_022cf08c.players[self->side&1].handCount);
 }
 return 0;
}
