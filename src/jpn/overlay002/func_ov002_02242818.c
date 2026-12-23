#include "../game/ov002_duel.h"

struct node { u16 kind; u16 owner:1; u16 rest:15; u16 pad4; u16 pad6; u16 arr8[5]; u16 f18; int f20; };
struct Self;
struct Global { char pad[0x5b8]; int state; };
extern struct Global data_ov002_022ce1a8;

extern int func_ov002_022574e0(int a0, int a1, int a2);
extern void func_ov002_0223dbd0(struct Self *self, int side, int slot);
extern u16 func_ov002_0223dda4(struct node *arg0, int arg1);
extern void func_ov002_021c4bbc(int side, int slot, int *out);
extern void func_ov002_0226b1a8(int arg0, int arg1, int arg2);
extern void func_ov002_021df690(int arg0, int arg1);
int func_ov002_02242818(struct node *self) {
 int side, slot;
 int info[11];
 int pair, value, player, limit, amount;
 switch (data_ov002_022ce1a8.state) {
 case 0:
  for (side=0; side<2; side++) {
   for (slot=0; slot<=4; slot++) {
    if (func_ov002_022574e0((int)self,side,slot)) {
     func_ov002_0223dbd0((struct Self *)self,side,slot);
     data_ov002_022ce1a8.state=10;
     return 0;
    }
   }
  }
  return 0;
 case 10:
  pair=func_ov002_0223dda4(self,0);
  pair=(u16)pair;
  func_ov002_021c4bbc((unsigned char)pair,(unsigned char)(pair>>8),info);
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
  func_ov002_0226b1a8(player,self->kind,amount);
  data_ov002_022ce1a8.state++;
  return 0;
 case 11:
  value=data_ov002_022cf08c.replyValues[0]*100;
  func_ov002_021df690(self->owner,value);
  self->arr8[2]=value;
  return 1;
 }
 return 0;
}
