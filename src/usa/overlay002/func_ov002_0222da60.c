typedef unsigned short u16;
typedef unsigned int u32;
typedef struct Card {
 u16 id;
 u16 side:1, slot:5, kind:6, pad2:2, flipped:1, pad3:1;
 u16 p4:2, blocked:1, p5:3, value:9, p6:1;
 u16 pad[3]; u16 count;
} Card;
struct Entry { u32 id:13, flag:1, pad:8, value:8, tail:2; int rest[4]; };
struct Bank { char pad[0x30]; struct Entry entries[11]; char tail[0x75c]; };
struct State { char pad[0x5a8]; int state; int index; };
extern struct Bank data_ov002_022cf08c[];
struct KindEntry { int kind; int pad[4]; };
struct KindBank { struct KindEntry entries[11]; char tail[0x78c]; };
extern struct KindBank data_ov002_022cf0c8[];
extern struct State data_ov002_022ce1a8;
extern int func_ov002_021bcf50(int self);
extern int func_ov002_022535a4(int ctx, int card_id, int arg2);
extern void func_ov002_021ae320(int a, int b);
extern void func_ov002_021af8f0(int player, int phase, int card, int arg);
extern int func_ov002_021afac0(void);
extern int *func_ov002_021afa94(void);
extern int func_ov002_021d8324(int,int,int,int,int,int,int);
extern int func_ov002_021b3ef8(int,int,int,int);
extern void func_ov002_021df5e4(int,int);
extern int func_ov002_021df728(Card *card,int side,int amount);
extern int func_ov002_021e277c(int arg0);
extern int func_ov002_021e1a34(int,int,int);
extern int func_ov002_021d8fd0(int flag,int arg1,int arg2);
extern int func_ov002_021bab58(int arg0,int arg1);
extern int func_ov002_021e2fc4(int arg0,int arg1,int arg2);
extern int func_ov002_021e26d0(int self_thing,int arg1);
extern void func_ov002_0226af64(int arg0);
extern int func_ov002_02211a74(Card *self,int arg1);
int func_ov002_0222da60(Card *self, int arg1) {
 int side, slot, kind, card, dest;
 struct Entry *entry;
 if (self->blocked) return 0;
 if (self->kind == 5) {
  side = self->side;
  slot = self->slot;
  kind = data_ov002_022cf0c8[side & 1].entries[slot].kind;
  card = 1;
  dest = func_ov002_021bcf50(side);
  if (self->value != data_ov002_022cf08c[self->side & 1].entries[self->slot].value * 2 + data_ov002_022cf08c[self->side & 1].entries[self->slot].flag) return 0;
  switch (kind) { case 0: card = 0x17ae; break; case 1: card = 0x17ad; break; }
  switch (data_ov002_022ce1a8.state) {
  case 128:
   if (func_ov002_022535a4(self->side,self->id,card) == 0) {
    func_ov002_021ae320(self->side,13); return 0;
   } else {
    func_ov002_021ae320(side,246); data_ov002_022ce1a8.index=1; return 127;
   }
  case 127:
   func_ov002_021af8f0(self->side,6,self->id,card); return 126;
  case 126:
   switch (func_ov002_021afac0()) {
   case 11:
    entry = (struct Entry *)func_ov002_021afa94();
    slot = ((struct Entry *)func_ov002_021afa94())->value * 2 + entry->flag;
    func_ov002_021d8324(side,11,slot,side,dest,1,0);
    if (func_ov002_021b3ef8(side,11,0x1379,slot) != 0) {
     func_ov002_021df5e4(side,0x1379); func_ov002_021df728(self,side,2000);
    }
    if (data_ov002_022ce1a8.index != 0) func_ov002_021e277c(side);
    break;
   case 13:
    func_ov002_021e1a34(side,(u16)card,dest); func_ov002_021e277c(side); break;
   }
   return 120;
  case 120:
   if (kind < 2) func_ov002_021d8fd0(side,slot,kind+1);
   if (func_ov002_021bab58(side,0x17ae) >= 0 && func_ov002_021bab58(side,0x17ad) >= 0) {
    func_ov002_021e2fc4(((side << 31) & 0x80000000) | 0x200000 | ((slot << 16) & 0x1f0000) | self->id,(u16)(data_ov002_022cf08c[side & 1].entries[slot].value * 2 + data_ov002_022cf08c[side & 1].entries[slot].flag),0);
   }
   return 0;
  case 110: func_ov002_021e26d0(side,1); return 109;
  case 109: func_ov002_0226af64(1-side); return 108;
  case 108: func_ov002_021e26d0(side,0); return 100;
  case 100: func_ov002_021e277c(side); return 0;
  }
 } else if (self->count != 0) return func_ov002_02211a74(self,arg1);
 return 0;
}


