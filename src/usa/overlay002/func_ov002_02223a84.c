#include "../game/ov002_duel.h"

struct Ov002287Self { u16 f_0; u16 f2_b0:1; u16 :15; u16 f_4; };
struct Self { u16 id; u16 side:1; u16 slot:5; u16 category:6; u16 mode:2; u16 rest:2; };
struct State { char pad[0x5a8]; int state; int choice; };
extern struct State data_ov002_022ce1a8;

extern int data_ov002_022cd664[];
extern int func_ov002_022286d4(struct Ov002287Self *self, int unused1);
extern int func_ov002_02281b80(unsigned int player);
extern int func_ov002_021ae434(int self,int a,int b,int c,int d,unsigned int flags);
extern void func_ov002_0226afe0(int arg0,int arg1,int arg2);
extern void func_ov002_0226b0a4(int arg0,int arg1,int arg2);
extern void Ov002_QueueRemoveFromPlayOrSendToGrave(int arg0,int idx,int arg2);
extern void func_ov002_021ae320(int a,int b);
extern void func_ov002_0226af64(int arg0);
extern void Ov002_QueueDeckShuffle(int arg0);
int func_ov002_02223a84(struct Self *self,int unused1) {
 if (self->category==2) return func_ov002_022286d4((struct Ov002287Self *)self,unused1);
 switch(data_ov002_022ce1a8.state) {
 case 0x80:
  if (!data_ov002_022cf08c.players[(1-self->side)&1].deckCount) return 0;
  if (data_ov002_022cd664[self->side]==1) {
   data_ov002_022cf08c.dialogResult=func_ov002_02281b80(1-self->side);
  } else {
   func_ov002_021ae434(0x104,0x1b8,0x1b9,0x1ba,0,0xf);
  }
  return 0x7f;
 case 0x7f:
  data_ov002_022ce1a8.choice=data_ov002_022cf08c.dialogResult;
  func_ov002_0226afe0(1-self->side,self->id,data_ov002_022cf08c.dialogResult);
  return 0x7e;
 case 0x7e:
  func_ov002_0226b0a4(1-self->side,self->id,data_ov002_022ce1a8.choice);
  return 0x7d;
 case 0x7d:
  if (data_ov002_022cf08c.replyValues[0]) {
   Ov002_QueueRemoveFromPlayOrSendToGrave(1-self->side,data_ov002_022cf08c.replyValues[1],1);
   return 0x7b;
  }
  func_ov002_021ae320(self->side,0xd);
  return 0x7c;
 case 0x7c:
  func_ov002_0226af64(self->side);
  return 0x7b;
 case 0x7b:
  Ov002_QueueDeckShuffle(1-self->side);
  return 0;
 }
 return 0;
}
