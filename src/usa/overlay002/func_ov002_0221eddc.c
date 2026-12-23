#include "../game/ov002_duel.h"

struct Card { u16 id; u16 side:1; u16 rest:15; u16 pad:2; u16 blocked:1; u16 rest4:13; u16 pad6; u16 saved; u16 current; };
struct State { char pad[0x5a8]; int mode; };
extern struct State data_ov002_022ce1a8;

extern void func_ov002_0226aea4(int arg0, int arg1, int arg2);
extern void func_ov002_021d46ac(unsigned short a0, unsigned short a1, unsigned short a2, unsigned short a3);
int func_ov002_0221eddc(struct Card *self) {
 Ov002CardWord *p;
 if (self->blocked) return 0;
 switch (data_ov002_022ce1a8.mode) {
 case 0x80:
  if (data_ov002_022cf08c.players[0].handCount==0 || data_ov002_022cf08c.players[1].handCount==0) return 0;
  func_ov002_0226aea4(self->side,self->id,1);
  return 0x7f;
 case 0x7f:
  p=data_ov002_022cf08c.players[(1-self->side)&1].hand;
  p+=data_ov002_022cf08c.replyValues[0];
  self->saved=p->index*2+p->player;
  func_ov002_0226aea4(1-self->side,self->id,1);
  return 0x7e;
 case 0x7e:
  p=data_ov002_022cf08c.players[self->side&1].hand;
  p+=data_ov002_022cf08c.replyValues[0];
  self->current=p->index*2+p->player;
  func_ov002_021d46ac(0x3f,(u16)(((1-self->side)&1)|0x16|((self->saved&0x3ff)<<6)),(u16)((self->side&1)|0x16|((data_ov002_022cf08c.players[self->side&1].handCount&0x3ff)<<6)),0);
  return 0x7d;
 case 0x7d:
  func_ov002_021d46ac(0x3f,(u16)((self->side&1)|0x16|((self->current&0x3ff)<<6)),(u16)(((1-self->side)&1)|0x16|((data_ov002_022cf08c.players[(1-self->side)&1].handCount&0x3ff)<<6)),0);
  return 0;
 }
 return 0;
}
