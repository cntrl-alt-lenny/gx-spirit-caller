#include "../game/ov002_duel.h"

struct Self { u16 id; u16 side:1; u16 rest:15; };
struct State { char pad[0x5a8]; int state; };
extern struct State data_ov002_022ce1a8;

extern int Ov002_CanActivateEffect(void *p, void *q);
extern int Ov002_CountMonstersInHand(int idx);
extern void Ov002_QueueSetHandOpen(int self_thing, int arg1);
extern void func_ov002_0226aea4(int arg0, int arg1, int arg2);
extern void Ov002_QueueCommand(u16 a0, u16 a1, u16 a2, u16 a3);
extern void func_ov002_021ae320(int a, int b);
int func_ov002_02221258(struct Self *self, void *q) {
 switch(data_ov002_022ce1a8.state) {
 case 0x80:
  if (Ov002_CanActivateEffect(self,q)==0) return 0;
  if (Ov002_CountMonstersInHand(1-self->side)==0) {
   Ov002_QueueSetHandOpen(1-self->side,1);
   return 0x6e;
  }
  func_ov002_0226aea4(self->side,self->id,1);
  return 0x7f;
 case 0x7f: {
  int side=self->side;
  int other=1-side;
  unsigned value=data_ov002_022cf08c.players[other&1].hand[data_ov002_022cf08c.replyValues[0]].index*2+
                 data_ov002_022cf08c.players[other&1].hand[data_ov002_022cf08c.replyValues[0]].player;
  unsigned count=data_ov002_022cf08c.players[side&1].handCount;
  Ov002_QueueCommand(0x3f,(u16)((other&1)|0x16|((value&0x3ff)<<6)),(u16)((side&1)|0x16|((count&0x3ff)<<6)),0);
  return 0;
 }
 case 0x6e:
  func_ov002_021ae320(self->side,0x11);
  return 0x64;
 case 0x64:
  Ov002_QueueSetHandOpen(1-self->side,0);
  return 0;
 }
 return 0;
}
