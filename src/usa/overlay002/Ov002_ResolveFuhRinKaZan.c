#include "../game/ov002_duel.h"

struct Ov002Self { u16 a; u16 b0:1; u16 pad:15; };
struct State { char pad[0x5a8]; int state; int choice; };
extern struct State data_ov002_022ce1a8;

extern int data_ov002_022cd664[];
extern int func_ov002_021e95b0(struct Ov002Self *self, int player, int idx);
extern int func_ov002_021eb7d8(struct Ov002Self *self, int player, int idx);
extern int Ov002_CountSlotsWhere(void *self, int (*fn)());
extern int Ov002_DrawCards(int a, int b);
extern u32 func_ov002_02257668(void *ctx, int (*cb)(void *, int, int));
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern int Ov002_DestroySlots(int a, int b);
extern void func_ov002_0226ae48(int arg0, int arg1, int arg2);
extern void func_ov002_0226afe0(int arg0, int arg1, int arg2);
extern int func_ov002_021f4170(int id, int index);
extern int func_ov002_021ae434(int id, int a, int b, int c, int d, int mask);
int Ov002_ResolveFuhRinKaZan(struct Ov002Self *self) {
 int mask, side, i;
 int a,b,c,d;
 switch (data_ov002_022ce1a8.state) {
 case 0x80:
  mask=0;
  if (Ov002_CountSlotsWhere(self, func_ov002_021e95b0)) mask |= 1;
  if (Ov002_CountSlotsWhere(self, func_ov002_021eb7d8)) mask |= 2;
  side=self->b0;
  if (data_ov002_022cf08c.players[(1-side)&1].handCount) mask |= 4;
  if (data_ov002_022cf08c.players[side&1].deckCount >= 2) {
   if (data_ov002_022cf08c.phase == 0 || Ov002_CountActiveCardsOf(1-side,0x178b,-1)==0) mask |= 8;
  }
  if (!mask) return 0;
  if (data_ov002_022cd664[self->b0] == 1) {
   for(i=0;i<4;i++) if (mask & (1<<i)) break;
   data_ov002_022cf08c.dialogResult=i;
  } else {
   a=func_ov002_021f4170(self->a,0);
   b=func_ov002_021f4170(self->a,1);
   c=func_ov002_021f4170(self->a,2);
   d=func_ov002_021f4170(self->a,3);
   func_ov002_021ae434(0x103,a,b,c,d,mask);
  }
  return 0x7f;
 case 0x7f:
  data_ov002_022ce1a8.choice=data_ov002_022cf08c.dialogResult;
  func_ov002_0226afe0(1-self->b0,self->a,data_ov002_022cf08c.dialogResult);
  return 0x7e;
 case 0x7e:
  switch(data_ov002_022ce1a8.choice) {
  case 0: Ov002_DestroySlots((int)self,func_ov002_02257668(self,(int (*)(void *,int,int))func_ov002_021e95b0)); break;
  case 1: Ov002_DestroySlots((int)self,func_ov002_02257668(self,(int (*)(void *,int,int))func_ov002_021eb7d8)); break;
  case 2: func_ov002_0226ae48(1-self->b0,1,2); break;
  case 3: Ov002_DrawCards(self->b0,2); break;
  }
  return 0;
 }
 return 0;
}
