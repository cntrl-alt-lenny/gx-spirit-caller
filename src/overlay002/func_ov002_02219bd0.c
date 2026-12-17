typedef unsigned short u16;
typedef unsigned int u32;
typedef struct { u16 id; u16 side:1; u16 rest:15; u16 pad:2; u16 flag:1; u16 more:13; u16 unk; u16 count[4]; } Obj;
struct Record { u32 card:13; u32 bit:1; u32 pad:8; u32 value:8; u32 pad2:2; };
typedef struct Record Record;
typedef struct { char pad[0x5a8]; int state, side, flags; } Global;
typedef struct { char pad[0xcec]; int side; } Duel;
extern Global data_ov002_022ce288;
extern Duel data_ov002_022d016c;
typedef struct { Record card; char pad[16]; } Entry;
typedef struct { char pad[0x30]; Entry cards[5]; char gap[0x1cc]; Record top; char tail[0x604]; } Player;
typedef struct { int count; char pad[0x864]; } Deck;
extern Player data_ov002_022cf16c[];
extern Deck data_ov002_022cf17c[];
extern int data_ov002_022cdc88[];
extern unsigned int func_0202b8a8(int id);
extern int func_0202e234(int x);
extern int func_0202e2c8(int unused0);
extern int func_0202e2f8(int unused0);
extern int func_0203058c(int a);
extern void func_ov002_021b91c4(int *dst,const int *src);
extern int func_ov002_021bc618(int arg0);
extern int func_ov002_021bc6c4(int arg0);
extern int func_ov002_021c988c(int player,int kind,int extra);
extern int func_ov002_021c9df0(int arg);
extern int func_ov002_021ca2b8(int a);
extern int func_ov002_021ca440(int arg0,int arg1);
extern void func_ov002_021d87dc(int arg0);
extern void func_ov002_021d8840(unsigned player,unsigned mask);
extern int func_ov002_021dea34(int a,int b);
extern int func_ov002_021df708(int arg0,int arg1);
/* This caller supplies three arguments to the four-parameter thunk. */
extern int func_ov002_021e13f4();
extern void func_ov002_021e2818(int player);
extern int func_ov002_021e286c(int arg0);
/* Neither call sets r0; the defined parameter is unused. */
extern void func_ov002_021e2b3c();
extern void func_ov002_021e2c5c();
extern void func_ov002_0227ac64(int a,Record *b,int c,int d,u32 e);
int func_ov002_02219bd0(Obj *self) {
 int i,j,side,id;
 if (self->flag) return 0;
 switch (data_ov002_022ce288.state) {
 case 0x80:
  self->count[0]=0; self->count[1]=0;
  for(i=0;i<2;i++) {
   for(j=0;j<5;j++) {
    Record *p=&data_ov002_022cf16c[i&1].cards[j].card;
    id=p->card;
    if(func_0202e234(id)!=0 && func_0202e2f8(id)==0 && func_0202e2c8(id)==0) self->count[p->bit]++;
   }
  }
  func_ov002_021dea34((int)self,0x1f001f);
  for(i=0;i<2;i++) {
   side=data_ov002_022d016c.side^i;
   if(self->count[side]!=0) func_ov002_021e286c(side);
  }
  return 0x7f;
 case 0x7f:
  data_ov002_022ce288.side=data_ov002_022d016c.side;
  self->count[2]=0; self->count[3]=0;
  i=func_ov002_021ca2b8(0);
  data_ov002_022ce288.flags=i|(func_ov002_021ca2b8(1)<<1);
  func_ov002_021e2b3c();
  return 0x7e;
 case 0x7e: {
  Player *row;
  if(data_ov002_022cf17c[data_ov002_022ce288.side&1].count!=0 && self->count[data_ov002_022ce288.side]!=0) {
   row=&data_ov002_022cf16c[data_ov002_022ce288.side&1];
   i=row->top.bit;
   id=row->top.card;
   side=data_ov002_022ce288.side;
   func_ov002_021df708(side,id);
   if(func_ov002_021c988c(side,13,0)==0) func_ov002_021e2818(side);
   func_ov002_021d87dc(side);
   if(func_0202e234(id)!=0) {
    self->count[side]--;
    if((int)func_0202b8a8(id)<5 && func_ov002_021ca440(side,id)!=0 && func_ov002_021c9df0(side)!=0 && func_ov002_021bc618(i)>0 && ((data_ov002_022ce288.flags>>i)&1)) {
     func_ov002_021b91c4(data_ov002_022cdc88,(const int *)&row->top);
     return 0x7d;
    }
   }
   return 0x7c;
  }
  return 0x7b;
 }
 case 0x7d: {
  Record *p=(Record *)data_ov002_022cdc88;
  i=p->bit;
  id=p->card;
  func_ov002_0227ac64(i,p,func_0203058c(id),1,0);
  self->count[i+2]|=1<<func_ov002_021bc6c4(i);
  return 0x7b;
 }
 case 0x7c:
  side=data_ov002_022ce288.side;
  func_ov002_021e13f4(side,1,side!=self->side);
 case 0x7b:
  side=data_ov002_022ce288.side;
  if(self->count[side]!=0) return 0x7e;
  data_ov002_022ce288.side=1-side;
  return data_ov002_022ce288.side!=data_ov002_022d016c.side?0x7e:0x78;
 case 0x78:
  for(i=0;i<2;i++) {
   side=data_ov002_022d016c.side^i;
   func_ov002_021d8840(side,self->count[side+2]);
  }
  func_ov002_021e2c5c();
  return 0;
 }
 return 0;
}
