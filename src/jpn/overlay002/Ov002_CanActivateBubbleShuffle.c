#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"

extern int Ov002_CountFittingSlotsOf(Ov002Effect *effect, int player);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_CanSpecialSummon(int player);
extern int Ov002_CountListableCards(int player, int card, int filter);
int Ov002_CanActivateBubbleShuffle(Ov002Effect *self) {
 unsigned i;
 if (Ov002_CountFittingSlotsOf(self, 1-self->player)==0) return 0;
 if (Ov002_CountFittingSlotsOf(self, self->player)==0) return 0;
 if (Ov002_CountActiveCards(0x13f2)!=0) return 0;
 if (Ov002_CanSpecialSummon(self->player)==0) return 0;
 i=0;
 if (i<gOv002_Duel.players[self->player&1].handCount) {
 do {
  if(Ov002_CountListableCards(self->player,self->id,i)!=0) return 2;
  i++;
 } while(i<gOv002_Duel.players[self->player&1].handCount);
 }
 return 0;
}
