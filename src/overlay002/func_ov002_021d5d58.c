typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned int u32;
struct Card { unsigned id:13; unsigned bit13:1; unsigned rest14:8; unsigned value:8; unsigned rest30:2; };
struct Entry { struct Card card; char pad[16]; };
struct Player { char pad[48]; struct Entry cards[5]; char tail[2004]; };
struct Flags { u32 flags; char pad[16]; };
struct FlagPlayer { struct Flags cards[5]; char tail[2052]; };
struct Counts { u16 count; char pad[18]; };
struct CountPlayer { struct Counts cards[5]; char tail[2052]; };
extern struct Player data_ov002_022cf16c[];
extern struct FlagPlayer data_ov002_022cf1ac[];
extern struct CountPlayer data_ov002_022cf1a4[];
extern int func_ov002_021b9ecc(int a, int b);
extern void func_ov002_021d479c(u16 a, u16 b, u16 c, u16 d);
extern int func_ov002_021d90c0(int flag, int arg1, int arg2);
extern int func_ov002_021d9144(int arg0, int arg1, int arg2);
extern int func_ov002_021e30b4(int arg0, int arg1, int arg2);
extern void func_ov002_021e2d94(int arg0, int arg1, int arg2, int arg3);
extern void func_ov002_02244fe4(int a, u32 b);
void func_ov002_021d5d58(int flag, u16 a, u16 b, int mode) {
 int p=(u8)a;
 int x=(u8)(a>>8);
 int q=(u8)b;
 int y=(u8)(b>>8);
 if(mode==10) {
  switch(data_ov002_022cf16c[p&1].cards[x].card.id) {
  case 0x13ea:
   func_ov002_021d90c0(p,x,1-q);
   break;
  }
  func_ov002_021d9144(p,x,0);
 }
 func_ov002_021d479c((u16)((flag?0x8000:0)|0x42),a,b,(u16)mode);
 {
 u32 f=data_ov002_022cf1ac[q&1].cards[y].flags;
 int s=(f>>6)&1;
 int t=((f>>1)|(f>>2))&1;
 int h=data_ov002_022cf1a4[q&1].cards[y].count;
 int r=h & ~s;
 if(r & ~t) {
  switch(func_ov002_021b9ecc(q,y)) {
  case 0x13c3: {
   struct Card *c=&data_ov002_022cf16c[q&1].cards[y].card;
   int id=func_ov002_021b9ecc(q,y);
   u16 index=(u16)(c->value*2+c->bit13);
   u32 packed=(((u32)q<<31)&0x80000000)|0x200000;
   packed |= 0x30000000;
   packed |= (y<<16)&0x1f0000;
   func_ov002_021e30b4(packed|(u16)id,index,a|((u32)b<<16));
   break;
  }
  case 0x186b: func_ov002_021e2d94(q,y,5,1); break;
  }
 }
 }
 func_ov002_02244fe4(0x18,a|((u32)b<<16));
}
