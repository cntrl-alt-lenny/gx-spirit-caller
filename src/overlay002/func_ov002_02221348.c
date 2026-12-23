#include "game/ov002_duel.h"

struct Self { u16 id; u16 side:1; u16 rest:15; };
struct State { char pad[0x5a8]; int state; };
extern struct State data_ov002_022ce288;

extern int func_ov002_02257b48(void *p, void *q);
extern int func_ov002_021c3bdc(int idx);
extern int func_ov002_021e27c0(int self_thing, int arg1);
extern void func_ov002_0226af94(int arg0, int arg1, int arg2);
extern void func_ov002_021d479c(u16 a0, u16 a1, u16 a2, u16 a3);
extern void func_ov002_021ae400(int a, int b);
int func_ov002_02221348(struct Self *self, void *q) {
 switch(data_ov002_022ce288.state) {
 case 0x80:
  if (func_ov002_02257b48(self,q)==0) return 0;
  if (func_ov002_021c3bdc(1-self->side)==0) {
   func_ov002_021e27c0(1-self->side,1);
   return 0x6e;
  }
  func_ov002_0226af94(self->side,self->id,1);
  return 0x7f;
 case 0x7f: {
  int side=self->side;
  int other=1-side;
  unsigned value=data_ov002_022cf16c.players[other&1].hand[data_ov002_022cf16c.replyValues[0]].index*2+
                 data_ov002_022cf16c.players[other&1].hand[data_ov002_022cf16c.replyValues[0]].player;
  unsigned count=data_ov002_022cf16c.players[side&1].handCount;
  func_ov002_021d479c(0x3f,(u16)((other&1)|0x16|((value&0x3ff)<<6)),(u16)((side&1)|0x16|((count&0x3ff)<<6)),0);
  return 0;
 }
 case 0x6e:
  func_ov002_021ae400(self->side,0x11);
  return 0x64;
 case 0x64:
  func_ov002_021e27c0(1-self->side,0);
  return 0;
 }
 return 0;
}
