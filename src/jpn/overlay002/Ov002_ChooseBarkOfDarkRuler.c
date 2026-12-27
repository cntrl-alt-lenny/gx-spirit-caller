#include "../game/ov002_duel.h"

struct node { u16 kind; u16 owner:1; u16 rest:15; u16 pad4; u16 pad6; u16 arr8[5]; u16 f18; int f20; };
struct Self;
struct Global { char pad[0x5b8]; int state; };
extern struct Global data_ov002_022ce1a8;

extern int Ov002_EffectFitsSlot(int effect, int player, int slot);
extern void Ov002_AddTarget(struct Self *effect, int player, int slot);
extern u16 Ov002_GetTargetSlot(struct node *arg0, int arg1);
extern void Ov002_ComputeCardStats(int player, int slot, int *ctx);
extern void Ov002_RequestNumber(int player, int effectId, int amount);
extern void Ov002_QueueLoseLifePointsAsCost(int player, int amount);
int Ov002_ChooseBarkOfDarkRuler(struct node *self) {
 int side, slot;
 int info[11];
 int pair, value, player, limit, amount;
 switch (data_ov002_022ce1a8.state) {
 case 0:
  for (side=0; side<2; side++) {
   for (slot=0; slot<=4; slot++) {
    if (Ov002_EffectFitsSlot((int)self,side,slot)) {
     Ov002_AddTarget((struct Self *)self,side,slot);
     data_ov002_022ce1a8.state=10;
     return 0;
    }
   }
  }
  return 0;
 case 10:
  pair=Ov002_GetTargetSlot(self,0);
  pair=(u16)pair;
  Ov002_ComputeCardStats((unsigned char)pair,(unsigned char)(pair>>8),info);
  value=info[5]>info[6]?info[5]:info[6];
  player=self->owner;
  limit=data_ov002_022cf08c.players[player & 1].lifePoints-1;
  if (value>=limit) value=limit;
  if (value>=0xffff) value=0xffff;
  amount=value/100;
  if (amount>=255) amount=255;
  if (amount==0) {
   self->arr8[2]=0;
   return 1;
  }
  Ov002_RequestNumber(player,self->kind,amount);
  data_ov002_022ce1a8.state++;
  return 0;
 case 11:
  value=data_ov002_022cf08c.replyValues[0]*100;
  Ov002_QueueLoseLifePointsAsCost(self->owner,value);
  self->arr8[2]=value;
  return 1;
 }
 return 0;
}
