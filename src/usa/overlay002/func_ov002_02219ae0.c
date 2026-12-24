#include "../game/ov002_duel.h"

typedef struct { u16 id; u16 side:1; u16 rest:15; u16 pad:2; u16 flag:1; u16 more:13; u16 unk; u16 count[4]; } Obj;
typedef struct { char pad[0x5a8]; int state, side, flags; } Global;
extern Global data_ov002_022ce1a8;

extern int data_ov002_022cdba8[];
extern unsigned int func_0202b854(int id);
extern int func_0202e1e0(int x);
extern int func_0202e274(int unused0);
extern int func_0202e2a4(int unused0);
extern int func_02030538(int a);
extern void func_ov002_021b90e4(int *dst,const int *src);
extern int func_ov002_021bc538(int arg0);
extern int func_ov002_021bc5e4(int arg0);
extern int func_ov002_021c97ac(int player,int kind,int extra);
extern int func_ov002_021c9d10(int arg);
extern int func_ov002_021ca1d8(int a);
extern int func_ov002_021ca360(int arg0,int arg1);
extern void func_ov002_021d86ec(int arg0);
extern void func_ov002_021d8750(unsigned player,unsigned mask);
extern int func_ov002_021de944(int a,int b);
extern void func_ov002_021df618(int arg0,int arg1);
/* This caller supplies three arguments to the four-parameter thunk. */
extern void func_ov002_021e1304();
extern void func_ov002_021e2728(int player);
extern int func_ov002_021e277c(int arg0);
/* Neither call sets r0; the defined parameter is unused. */
extern void func_ov002_021e2a4c();
extern void func_ov002_021e2b6c();
extern void func_ov002_0227ab74(int a,Ov002CardWord *b,int c,int d,u32 e);
int func_ov002_02219ae0(Obj *self) {
 int i,j,side,id;
 if (self->flag) return 0;
 switch (data_ov002_022ce1a8.state) {
 case 0x80:
  self->count[0]=0; self->count[1]=0;
  for(i=0;i<2;i++) {
   for(j=0;j<5;j++) {
    Ov002CardWord *p = &data_ov002_022cf08c.players[i&1].slots[j].card;
    id=p->id;
    if(func_0202e1e0(id)!=0 && func_0202e2a4(id)==0 && func_0202e274(id)==0) self->count[p->player]++;
   }
  }
  func_ov002_021de944((int)self,0x1f001f);
  for(i=0;i<2;i++) {
   side=data_ov002_022cf08c.turnPlayer^i;
   if(self->count[side]!=0) func_ov002_021e277c(side);
  }
  return 0x7f;
 case 0x7f:
  data_ov002_022ce1a8.side=data_ov002_022cf08c.turnPlayer;
  self->count[2]=0; self->count[3]=0;
  i=func_ov002_021ca1d8(0);
  data_ov002_022ce1a8.flags=i|(func_ov002_021ca1d8(1)<<1);
  func_ov002_021e2a4c();
  return 0x7e;
 case 0x7e: {
  Ov002Player *row;
  if(data_ov002_022cf08c.players[data_ov002_022ce1a8.side&1].deckCount!=0 && self->count[data_ov002_022ce1a8.side]!=0) {
   row=&data_ov002_022cf08c.players[data_ov002_022ce1a8.side&1];
   i=row->deck[0].player;
   id=row->deck[0].id;
   side=data_ov002_022ce1a8.side;
   func_ov002_021df618(side,id);
   if(func_ov002_021c97ac(side,13,0)==0) func_ov002_021e2728(side);
   func_ov002_021d86ec(side);
   if(func_0202e1e0(id)!=0) {
    self->count[side]--;
    if((int)func_0202b854(id)<5 && func_ov002_021ca360(side,id)!=0 && func_ov002_021c9d10(side)!=0 && func_ov002_021bc538(i)>0 && ((data_ov002_022ce1a8.flags>>i)&1)) {
     func_ov002_021b90e4(data_ov002_022cdba8,(const int *)row->deck);
     return 0x7d;
    }
   }
   return 0x7c;
  }
  return 0x7b;
 }
 case 0x7d: {
  Ov002CardWord *p=(Ov002CardWord *)data_ov002_022cdba8;
  i=p->player;
  id=p->id;
  func_ov002_0227ab74(i,p,func_02030538(id),1,0);
  self->count[i+2]|=1<<func_ov002_021bc5e4(i);
  return 0x7b;
 }
 case 0x7c:
  side=data_ov002_022ce1a8.side;
  func_ov002_021e1304(side,1,side!=self->side);
 case 0x7b:
  side=data_ov002_022ce1a8.side;
  if(self->count[side]!=0) return 0x7e;
  data_ov002_022ce1a8.side=1-side;
  return data_ov002_022ce1a8.side!=data_ov002_022cf08c.turnPlayer?0x7e:0x78;
 case 0x78:
  for(i=0;i<2;i++) {
   side=data_ov002_022cf08c.turnPlayer^i;
   func_ov002_021d8750(side,self->count[side+2]);
  }
  func_ov002_021e2b6c();
  return 0;
 }
 return 0;
}
