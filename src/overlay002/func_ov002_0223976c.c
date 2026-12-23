typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned int u32;
struct Self { u16 id; u16 player:1; u16 row:5; u16 rest:10; u16 pad4:6; u16 value:9; u16 pad5:1; char pad6[14]; int key; };
struct Record { u32 id:13; u32 bit:1; u32 pad:8; u32 value:8; u32 pad2:2; };
struct Entry { struct Record card; char pad[16]; };
struct Player { char pad[48]; struct Entry cards[11]; char gap[780]; struct Record hand[64]; char tail[848]; };
struct State { char pad[0x5a8]; int step; int saved; };
typedef struct { unsigned short w0; unsigned short bit0:1; unsigned short pad1:13; unsigned short bit14:1; unsigned short pad15:1; } S021ff3bc;
struct Counter { u16 value; char pad[18]; };
struct Counts { struct Counter slots[11]; char tail[1932]; };
extern struct Player data_ov002_022cf16c[];
extern struct Counts data_ov002_022cf1a4[];
extern struct State data_ov002_022ce288;
struct Card { u16 id:13; u16 rest:3; u16 other; };
extern struct Card data_ov002_022d0250[];
extern int func_ov002_021ff3bc(S021ff3bc *p, int unused1);
extern int func_ov002_021b947c(int a);
extern int func_0202e234(int x);
extern int func_ov002_021c33e4(int a,int b,int c);
extern int func_ov002_021bc6c4(int arg0);
extern int func_ov002_0227adb8(int side,void *p,int c,int d);
extern int func_ov002_021d59cc(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
int func_ov002_0223976c(struct Self *self, int arg) {
 int packed,side,slot;
 if (self->value != data_ov002_022cf16c[self->player&1].cards[self->row].card.value*2 + data_ov002_022cf16c[self->player&1].cards[self->row].card.bit) return 0;
 if (data_ov002_022cf1a4[self->player&1].slots[self->row].value==0) return 0;
 switch(data_ov002_022ce288.step) {
 case 0x80:
  if(func_ov002_021ff3bc((S021ff3bc *)self,arg)==0) return 0;
  packed=func_ov002_021b947c(self->key);
  side=packed&0xff;
  slot=(u16)((u32)packed>>16);
  if (((int)(u16)packed>>8&0xff)==0xe && func_0202e234(data_ov002_022d0250[self->key].id)!=0 && func_ov002_021c33e4(self->player,side,slot)!=0) {
   data_ov002_022ce288.saved=func_ov002_021bc6c4(self->player);
   func_ov002_0227adb8(self->player,&data_ov002_022cf16c[side&1].hand[slot],1,(u32)self->id<<16);
   return 0x7f;
  }
  return 0;
 case 0x7f:
  func_ov002_021d59cc(self->player,data_ov002_022ce288.saved,(u16)((u8)self->player|((u8)self->row<<8)),7,0);
 }
 return 0;
}
