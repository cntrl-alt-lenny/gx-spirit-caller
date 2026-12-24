#include "game/ov002_duel.h"

struct Self { u16 id; u16 side:1, rest:15; u16 pad:2, blocked:1, rest4:13; u16 gap[2]; u16 card, value, count; };
struct node; struct Node;
struct State { char pad[0x5a8]; int state, count; };
extern struct State data_ov002_022ce288;

extern int data_ov002_022cdc88[];
extern int data_ov002_022cd744[];
extern u16 func_ov002_0223de94(struct node *, int);
extern int func_ov002_0223df38(struct Node *, int, int *);
extern int func_ov002_0225764c(int, int, int);
extern int func_ov002_021de9d4(int, int, int);
extern int func_ov002_021b9ba0(Ov002CardWord *);
extern int func_ov002_0223b468(int);
extern int func_ov002_0225368c(int, int, int);
extern int func_ov002_0223bcb4(int, int, int *);
extern int func_ov002_021bb068(int);
extern int func_ov002_021bae7c(int, int, int);
extern int func_ov002_021b99b4(int, int);
extern int func_ov002_021c33e4(int, int, int);
extern int func_ov002_021ca2b8(int a);
extern int func_ov002_021bc618(int);
extern int func_ov002_021ae484(int);
extern void func_ov002_021e2b3c(int);
extern void func_ov002_0227adb8(int side, void *p, int c, int d);
/* The original caller supplies no arguments to this unused-argument function. */
extern void func_ov002_021e2c5c();
int func_ov002_0221cbd8(struct Self *self) {
 int lo, hi;
 int raw = func_ov002_0223de94((struct node *)self, 0);
 lo = (u8)raw;
 hi = (u8)((u16)raw >> 8);
 if (self->blocked) return 0;
 switch (data_ov002_022ce288.state) {
 case 0x80: {
  Ov002Slot *row;
  int required;
  if (!func_ov002_0223df38((struct Node *)self,0,0)) return 0;
  if (!func_ov002_0225764c((int)self,lo,hi)) return 0;
  row = data_ov002_022cf16c.players[lo & 1].slots;
  self->card = row[hi].card.id;
  self->value = row[hi].card.index * 2 + row[hi].card.player;
  func_ov002_021de9d4((int)self,lo,hi);
  if (!func_ov002_021b9ba0(&row[hi].card)) return 0;
  required = func_ov002_0223b468(self->card);
  self->count = func_ov002_0225368c(self->side,self->id,self->value);
  if (self->count < required) return 0;
  if (!func_ov002_0223bcb4(self->card,self->count,data_ov002_022cdc88)) return 0;
  if (func_ov002_021bb068(0x159d)) {
   if (!func_ov002_021bae7c(self->side,0x158b,-1)) return 0;
  }
  return 0x7f;
 }
 case 0x7f: {
  int i;
  int count = self->count;
  Ov002Slot *p;
  i=0;
  if (count > 0) {
  p = (Ov002Slot *)data_ov002_022cdc88;
  do {
   int slot = func_ov002_021b99b4(self->side,p->card.index*2+p->card.player);
   if (!func_ov002_021c33e4(self->side,self->side,slot)) return 0;
   i++;
   p=(Ov002Slot *)((char *)p+4);
  } while (i<count);
  }
  if (!func_ov002_021ca2b8(self->side)) return 0;
  if (func_ov002_021bc618(self->side)<count) return 0;
  if (data_ov002_022cd744[self->side]==1) data_ov002_022cf16c.dialogResult=1;
  else func_ov002_021ae484(0x59);
  return 0x7d;
 }
 case 0x7d:
  if (!data_ov002_022cf16c.dialogResult) return 0;
  data_ov002_022ce288.count=0;
  func_ov002_021e2b3c(0);
  return 0x7c;
 case 0x7c: {
  int count=self->count;
  func_ov002_0227adb8(self->side,&data_ov002_022cdc88[data_ov002_022ce288.count],1,0);
  data_ov002_022ce288.count++;
  return data_ov002_022ce288.count<count ? 0x7c : 0x7b;
 }
 case 0x7b: func_ov002_021e2c5c(); return 0;
 default: return 0;
 }
}
