#include "../game/ov002_duel.h"

struct Node {
 u16 f0;
 u16 player:1; u16 slot:5; u16 kind:6; u16 rest2:4;
 u16 rest4:6; u16 value:9; u16 top4:1;
};

extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effect, int kind,
        unsigned short value);
extern int Ov002_CanChangeControl(int player, int slot, int cardId);
extern void Ov002_RequestChangeControl(int player,int slot);
struct Ov002Effect;
extern int Ov002_ResolveRemoveGraveTargets(struct Node *effect, struct Ov002Effect *unused);
int Ov002_ResolveGiveControlOrRemoveGraveCards(struct Node *self, struct Ov002Effect *arg1) {
 if (self->kind==6) {
  int player=self->player;
  int slot=self->slot;
  int value=self->value;
  Ov002CardWord *key = &gOv002_Duel.players[player&1].slots[slot].card;
  if (value != key->index*2+key->player) return 0;
  Ov002_QueueAddSlotEffect(player,slot,self->f0,5,(u16)(1-player));
  if (Ov002_CanChangeControl(self->player,self->slot,self->f0)) {
   Ov002_RequestChangeControl(self->player,self->slot);
  }
 } else {
  return Ov002_ResolveRemoveGraveTargets(self,arg1);
 }
 return 0;
}
