#include "../game/ov002_effect.h"
#include "../game/ov002_duel.h"

extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effect, int kind,
        unsigned short value);
extern int Ov002_CanChangeControl(int player, int slot, int cardId);
extern void Ov002_RequestChangeControl(int player,int slot);
extern int Ov002_ResolveRemoveGraveTargets(Ov002Effect *effect, Ov002Effect *unusedPrevious);
int Ov002_ResolveGiveControlOrRemoveGraveCards(Ov002Effect *self, Ov002Effect *arg1) {
 if (self->event==6) {
  int player=self->player;
  int slot=self->slot;
  int value=self->copy;
  Ov002CardWord *key = &gOv002_Duel.players[player&1].slots[slot].card;
  if (value != key->index*2+key->player) return 0;
  Ov002_QueueAddSlotEffect(player,slot,self->id,5,(u16)(1-player));
  if (Ov002_CanChangeControl(self->player,self->slot,self->id)) {
   Ov002_RequestChangeControl(self->player,self->slot);
  }
 } else {
  return Ov002_ResolveRemoveGraveTargets(self,arg1);
 }
 return 0;
}
