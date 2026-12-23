typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned int u32;
typedef struct { u16 player:1; u16 kind:5; u16 index:8; u16 b14:1; u16 b15:1; } Loc;
typedef struct { u32 id:13; u32 flag13:1; u32 rest:8; u32 hi:8; u32 top:2; } Card;
typedef struct { u16 a,src,dst,flags; char pad[0x804]; int active,state,unused; Card card; } State;
typedef struct { Card card; u16 f4; u16 f6; u16 f8; u16 fa; u32 fc; u32 f10; } Slot;
typedef struct { char pad[0x30]; Slot cards[12]; char tail[0x748]; } Player;
struct Ov002B2240Arg;
extern State data_ov002_022ce950;
extern int data_ov002_022cf168;
extern Player data_ov002_022cf16c[];
extern int data_ov002_022cd73c[];
typedef struct { char pad[0xd4]; u32 mask; } Field;
extern Field data_ov002_022d016c;
extern void *func_ov002_021c93f0(int player,int kind,int extra);
extern void func_ov002_021b91c4(int *dst,const int *src);
extern int func_ov002_021b0c04(int self,int arg1);
extern int func_ov002_0229cd70(int a,int b,int c);
/* The original supplies only two arguments to this four-argument wrapper. */
extern int func_ov002_0229cd5c();
extern void func_ov002_021b2e04(int from,u16 to);
extern void func_ov002_021b2240(struct Ov002B2240Arg *self);
extern int func_ov002_0229ade0(int a,int b,int c,int d);
void func_ov002_021cc63c(void) {
 int src=data_ov002_022ce950.src;
 int a=(u8)src;
 int b=(u8)(src>>8);
 int dst=data_ov002_022ce950.dst;
 int c=(u8)dst;
 int d=(u8)(dst>>8);
 Loc from,to;
 switch(data_ov002_022ce950.state) {
 case 0:
  if(b<=10 && d<=10) { data_ov002_022ce950.state++; return; }
  data_ov002_022ce950.active=0; return;
 case 1:
  func_ov002_021b91c4(&data_ov002_022cf168,func_ov002_021c93f0(a,b,0));
  if(c==data_ov002_022cd73c[1] && b<=4 && d<=4) func_ov002_021b0c04(0x2d,1);
  from.player=(u16)a;
  from.kind=(u16)b;
  from.index=0;
  from.b15=data_ov002_022cf16c[a&1].cards[b].f6;
  from.b14=data_ov002_022cf16c[a&1].cards[b].f8;
  to.player=(u16)c;
  to.kind=(u16)d;
  to.index=0;
  to.b15=from.b15;
  to.b14=from.b14;
  if(d>=5) to.b15=0;
  func_ov002_0229cd70((int)&data_ov002_022cf16c[c&1].cards[d],(int)(&data_ov002_022cf16c[a&1].cards[b]),20);
  func_ov002_021b91c4((int *)&data_ov002_022cf16c[c&1].cards[d],&data_ov002_022cf168);
  func_ov002_0229cd5c(&data_ov002_022cf16c[a&1].cards[b],20);
  data_ov002_022d016c.mask&=~(1<<(b+(a<<4)));
  if(a!=c) data_ov002_022cf16c[c&1].cards[d].f10&=~0x200000;
  func_ov002_021b2e04((u16)((u8)a|((u8)b<<8)),(u16)((u8)c|((u8)d<<8)));
  if(d>=5) {
   func_ov002_021b2240((struct Ov002B2240Arg *)&data_ov002_022cf16c[c&1].cards[d]);
   data_ov002_022cf16c[c&1].cards[d].f6 = 0;
   data_ov002_022cf16c[c&1].cards[d].fc = 0;
  }
  func_ov002_0229ade0(0x18,(u16)(data_ov002_022ce950.card.hi*2+data_ov002_022ce950.card.flag13),*(u16 *)&from,*(u16 *)&to);
  data_ov002_022ce950.state++; return;
 default: data_ov002_022ce950.active=0; return;
 }
}
