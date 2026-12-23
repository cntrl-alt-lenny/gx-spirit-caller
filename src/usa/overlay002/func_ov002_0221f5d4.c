typedef unsigned short u16;
typedef unsigned char u8;
struct Card { u16 id; u16 flags; u16 pad:2; u16 blocked:1; u16 rest:13; };
struct node { char pad[8]; u16 arr8[5]; u16 f18; };
struct Node;
typedef struct { u16 f0; u16 flag0:1; u16 field:5; u16 rest:10; } Card021c1e44;
struct Ov002Self;
struct State { char pad[0x5a8]; int mode; };
struct Flags { char pad[0xd0]; unsigned flags; };
struct Context { int side, player; char pad[0x18]; int slot; };
struct Packed { unsigned low:13; unsigned flag:1; unsigned middle:8; unsigned index:8; unsigned high:2; };
struct Row { struct Packed p; char tail[16]; };
struct Player { int value; char tail[0x34]; };
extern struct State data_ov002_022ce1a8;
extern struct Flags data_ov002_022d008c;
extern struct Context data_ov002_022cd314;
extern struct Player data_ov002_022cd34c[];
extern char data_ov002_022cf08c[], data_ov002_022cf0c4[], data_ov002_022cf0c2[];
extern int func_ov002_0223de48(struct Node *self,int idx,int *out);
extern u16 func_ov002_0223dda4(struct node *arg0,int arg1);
extern int func_ov002_021c1d64(Card021c1e44 *a0,int a1,int a2);
extern void func_ov002_021d46ac(u16 a0,u16 a1,u16 a2,u16 a3);
extern void func_ov002_021e2be4(int bit,int val);
extern int func_ov002_021d6718(struct Ov002Self *self,int player,int idx,int arg3,int arg4);
extern int func_ov002_021be3c0(int a,int b,int c);
extern int func_ov002_021c023c(int arg0,int unused1);
extern int func_ov002_021c026c(int a,int b,int c);
extern int func_ov002_021bf1b4(int a,int b,int c,int d,int e);
extern void func_ov002_0226b114(unsigned int arg);
int func_ov002_0221f5d4(struct Card *self) {
 int side, slot, pair, valid;
 struct Row *p;
 switch(data_ov002_022ce1a8.mode) {
 case 0x80:
  if(self->blocked) return 0;
  if(data_ov002_022d008c.flags & 1) return 0;
  if(!((data_ov002_022d008c.flags >> 1)&1)) return 0;
  valid=0;
  if(func_ov002_0223de48((struct Node *)self,1,0)) {
   pair=func_ov002_0223dda4((struct node *)self,1);
   side=(u8)pair; slot=(u8)((u16)pair>>8);
   if(*(u16 *)(data_ov002_022cf0c4+(side&1)*0x868+slot*20)) valid=1;
  }
  if(!valid) return 0;
  if(func_ov002_0223de48((struct Node *)self,0,0)) {
   pair=func_ov002_0223dda4((struct node *)self,0);
   side=(u8)pair; slot=(u8)((u16)pair>>8);
   if(*(u16 *)(data_ov002_022cf0c4+(side&1)*0x868+slot*20) && !func_ov002_021c1d64((Card021c1e44 *)self,side,slot)) {
    func_ov002_021d46ac((u16)((side?0x8000:0)|0x1b),(u16)slot,1,0);
    func_ov002_021e2be4(1,0);
    return 0x7f;
   }
  }
  return 0;
 case 0x7f: { int side, slot, pair;
  if(data_ov002_022cd314.slot<5) {
   p=(struct Row *)(data_ov002_022cf08c+(data_ov002_022cd314.player&1)*0x868+0x30);
   if(data_ov002_022cd34c[1-data_ov002_022cd314.side].value != p[data_ov002_022cd314.slot].p.index*2+p[data_ov002_022cd314.slot].p.flag) return 0;
  }
  if(func_ov002_0223de48((struct Node *)self,1,0)) {
   pair=func_ov002_0223dda4((struct node *)self,1);
   side=(u8)pair; slot=(u8)((u16)pair>>8);
   if(*(u16 *)(data_ov002_022cf0c4+(side&1)*0x868+slot*20) && !func_ov002_021c1d64((Card021c1e44 *)self,side,slot)) {
    if(*(u16 *)(data_ov002_022cf0c2+(side&1)*0x868+slot*20)) func_ov002_021d6718((struct Ov002Self *)self,side,slot,0,0);
    return 0x7e;
   }
  }
  return 0;
 } case 0x7e:
  pair=func_ov002_0223dda4((struct node *)self,1);
  side=(u8)pair; slot=(u8)((u16)pair>>8);
  if(!func_ov002_021be3c0(side,slot,0)) return 0;
  if(data_ov002_022cd314.slot>=5) {
   if(!func_ov002_021c023c(side,slot) && !func_ov002_021c026c(side,slot,1)) return 0;
   func_ov002_021d46ac((u16)((side?0x8000:0)|0x1a),(u16)slot,1,0);
  } else {
   if(!func_ov002_021bf1b4(side,slot,data_ov002_022cd314.player,data_ov002_022cd314.slot,0)) return 0;
   func_ov002_021d46ac((u16)((side?0x8000:0)|0x19),(u16)slot,(u16)data_ov002_022cd314.slot,(u16)data_ov002_022cd314.player);
  }
  return 0x7d;
 case 0x7d:
  func_ov002_0226b114(0); return 0;
 }
 return 0;
}



