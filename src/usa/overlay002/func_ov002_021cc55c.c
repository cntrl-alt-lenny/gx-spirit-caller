typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned int u32;
typedef struct { u16 player:1; u16 kind:5; u16 index:8; u16 b14:1; u16 b15:1; } Loc;
typedef struct { u32 id:13; u32 flag13:1; u32 rest:8; u32 hi:8; u32 top:2; } Card;
typedef struct { u16 a,src,dst,flags; char pad[0x804]; int active,state,unused; Card card; } State;
typedef struct { Card card; u16 f4; u16 f6; u16 f8; u16 fa; u32 fc; u32 f10; } Slot;
typedef struct { char pad[0x30]; Slot cards[12]; char tail[0x748]; } Player;
struct Ov002B2240Arg;
extern State data_ov002_022ce870;
extern int data_ov002_022cf088;
extern Player data_ov002_022cf08c[];
extern int data_ov002_022cd65c[];
typedef struct { char pad[0xd4]; u32 mask; } Field;
extern Field data_ov002_022d008c;
extern void *func_ov002_021c9310(int player,int kind,int extra);
extern void func_ov002_021b90e4(int *dst,const int *src);
extern void func_ov002_021b0b24(int self,int arg1);
extern int func_ov002_0229cc60(int a,int b,int c);
extern void func_ov002_0229cc4c(void *dst, int size);
extern void func_ov002_021b2d24(int from,u16 to);
extern void func_ov002_021b2160(struct Ov002B2240Arg *self);
extern int func_ov002_0229acd0(int a,int b,int c,int d);
void func_ov002_021cc55c(void) {
 int src=data_ov002_022ce870.src;
 int a=(u8)src;
 int b=(u8)(src>>8);
 int dst=data_ov002_022ce870.dst;
 int c=(u8)dst;
 int d=(u8)(dst>>8);
 Loc from,to;
 switch(data_ov002_022ce870.state) {
 case 0:
  if(b<=10 && d<=10) { data_ov002_022ce870.state++; return; }
  data_ov002_022ce870.active=0; return;
 case 1:
  func_ov002_021b90e4(&data_ov002_022cf088,func_ov002_021c9310(a,b,0));
  if(c==data_ov002_022cd65c[1] && b<=4 && d<=4) func_ov002_021b0b24(0x2d,1);
  from.player=(u16)a;
  from.kind=(u16)b;
  from.index=0;
  from.b15=data_ov002_022cf08c[a&1].cards[b].f6;
  from.b14=data_ov002_022cf08c[a&1].cards[b].f8;
  to.player=(u16)c;
  to.kind=(u16)d;
  to.index=0;
  to.b15=from.b15;
  to.b14=from.b14;
  if(d>=5) to.b15=0;
  func_ov002_0229cc60((int)&data_ov002_022cf08c[c&1].cards[d],(int)(&data_ov002_022cf08c[a&1].cards[b]),20);
  func_ov002_021b90e4((int *)&data_ov002_022cf08c[c&1].cards[d],&data_ov002_022cf088);
  func_ov002_0229cc4c(&data_ov002_022cf08c[a&1].cards[b],20);
  data_ov002_022d008c.mask&=~(1<<(b+(a<<4)));
  if(a!=c) data_ov002_022cf08c[c&1].cards[d].f10&=~0x200000;
  func_ov002_021b2d24((u16)((u8)a|((u8)b<<8)),(u16)((u8)c|((u8)d<<8)));
  if(d>=5) {
   func_ov002_021b2160((struct Ov002B2240Arg *)&data_ov002_022cf08c[c&1].cards[d]);
   data_ov002_022cf08c[c&1].cards[d].f6 = 0;
   data_ov002_022cf08c[c&1].cards[d].fc = 0;
  }
  func_ov002_0229acd0(0x18,(u16)(data_ov002_022ce870.card.hi*2+data_ov002_022ce870.card.flag13),*(u16 *)&from,*(u16 *)&to);
  data_ov002_022ce870.state++; return;
 default: data_ov002_022ce870.active=0; return;
 }
}
