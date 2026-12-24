typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned int u32;
typedef struct { u16 player:1, kind:5, index:8, b14:1, b15:1; } Loc;
typedef struct { u32 id:13, flag13:1, b14:1, mode:2, b17:1, b18:1, b19:1, b20:1, b21:1, hi:8, top:2; } Card;
typedef struct { Card card; char pad[16]; } Entry;
typedef struct { char pad[48]; Entry cards[12]; char tail[0x748]; } Player;
typedef struct { u16 a,src,dst,id; char pad[0x804]; int active,state,unused; Card card; } State;
extern State data_ov002_022ce870;
extern char data_ov002_022cf08c[];
extern char data_ov002_022cf0cc[], data_ov002_022cf0c2[], data_ov002_022cf0c4[];
extern void func_ov002_021b0b24(int self,int arg1);
extern void func_ov002_021b2d24(int from,u16 to);
extern int func_ov002_0229acd0(int a,int b,int c,int d);
extern void func_ov002_0229cc60(int a,int b,int c);
static inline void copyEntry(const Entry *src, Entry *dst) {
 func_ov002_0229cc60((int)dst,(int)src,sizeof(Entry));
}
void Ov002_CommandSwapSlots(void) {
 int a=data_ov002_022ce870.src & 0xff;
 int b=(data_ov002_022ce870.src >> 8) & 0xff;
 int c=data_ov002_022ce870.dst & 0xff;
 int d=(data_ov002_022ce870.dst >> 8) & 0xff;
 Entry tmp;
 Loc from,to;
 switch(data_ov002_022ce870.state) {
 case 0:
  if (!((Entry *)(data_ov002_022cf08c+(a&1)*0x868+0x30+b*20))->card.id) {data_ov002_022ce870.active=0; return;}
  if (!((Entry *)(data_ov002_022cf08c+(c&1)*0x868+0x30+d*20))->card.id) {data_ov002_022ce870.active=0; return;}
  copyEntry((Entry *)(data_ov002_022cf08c+(c&1)*0x868+0x30+d*20),&tmp);
  copyEntry((Entry *)(data_ov002_022cf08c+(a&1)*0x868+0x30+b*20),(Entry *)(data_ov002_022cf08c+(c&1)*0x868+0x30+d*20));
  copyEntry(&tmp,(Entry *)(data_ov002_022cf08c+(a&1)*0x868+0x30+b*20));
  ((Card *)(data_ov002_022cf0cc+(a&1)*0x868+b*20))->b21=0;
  ((Card *)(data_ov002_022cf0cc+(c&1)*0x868+d*20))->b21=0;
  func_ov002_021b2d24((u16)((u8)a | ((u8)b<<8)),(u16)((u8)(c+2) | ((u8)d<<8)));
  func_ov002_021b2d24((u16)((u8)c | ((u8)d<<8)),(u16)((u8)a | ((u8)b<<8)));
  func_ov002_021b2d24((u16)((u8)(c+2) | ((u8)d<<8)),(u16)((u8)c | ((u8)d<<8)));
  data_ov002_022ce870.id=((Entry *)(data_ov002_022cf08c+(a&1)*0x868+0x30+b*20))->card.id;
  data_ov002_022ce870.card.id=((Entry *)(data_ov002_022cf08c+(c&1)*0x868+0x30+d*20))->card.id;
  ((Entry *)(data_ov002_022cf08c+(a&1)*0x868+0x30+b*20))->card.id=0;
  ((Entry *)(data_ov002_022cf08c+(c&1)*0x868+0x30+d*20))->card.id=0;
  data_ov002_022ce870.state++;
  return;
 case 1:
  if (b<=4 && d<=4) func_ov002_021b0b24(0x2d,1);
  from.player=(u16)a;
  from.kind=(u16)b;
  from.index=0;
  from.b15=*(u16 *)(data_ov002_022cf0c2+(a&1)*0x868+b*20);
  from.b14=*(u16 *)(data_ov002_022cf0c4+(a&1)*0x868+b*20);
  to.player=(u16)c;
  to.kind=(u16)d;
  to.index=0;
  to.b15=*(u16 *)(data_ov002_022cf0c2+(c&1)*0x868+d*20);
  to.b14=*(u16 *)(data_ov002_022cf0c4+(c&1)*0x868+d*20);
  func_ov002_0229acd0(0x19,0,*(u16 *)&from,*(u16 *)&to);
  data_ov002_022ce870.state++;
  return;
 case 2:
  ((Entry *)(data_ov002_022cf08c+(a&1)*0x868+0x30+b*20))->card.id=data_ov002_022ce870.id;
  ((Entry *)(data_ov002_022cf08c+(c&1)*0x868+0x30+d*20))->card.id=data_ov002_022ce870.card.id;
  break;
 }
 data_ov002_022ce870.active=0;
}
