#include "../game/ov002_duel.h"

struct Self { u16 id; u16 side:1, pad:11, mode:2, rest:2; char gap[16]; unsigned int value; };
struct Node;
struct node;

extern struct { char pad[0x5a8]; int state; } data_ov002_022ce1a8;
extern int func_ov002_0223de48(struct Node *self, int idx, int *out);
extern u16 func_ov002_0223dda4(struct node *arg0, int arg1);
extern int func_ov002_02257564(int arg0, int arg1, int arg2);
extern int func_ov002_021de588(void *self, int side, int slot, int mask);
extern int func_0202e2a4(int unused0);
extern int func_ov002_021c1008(int side, int slot, int mode);
extern void func_ov002_021e267c(int player, int a, int b, int c);
extern unsigned int func_ov002_021b939c(int idx);
extern void func_ov002_021d8384(int a0,int a1,int a2,int a3,int a4,int a5,int a6);
extern int func_0202e1e0(int x);
extern int func_ov002_021de390(int arg0,int arg1,int arg2,int arg3);
extern void func_ov002_021e2ca4(int arg0,int arg1,int arg2,int arg3);
int func_ov002_0221d340(struct Self *self) {
 int lo, hi;
 unsigned int raw;
 int number, side;
 if (self->mode == 0) {
  if (func_ov002_0223de48((struct Node *)self,0,0)) {
   raw=func_ov002_0223dda4((struct node *)self,0);
   lo=(u8)raw;
   hi=(u8)((u16)raw >> 8);
   if (func_ov002_02257564((int)self,lo,hi)) {
    Ov002Slot *rows = data_ov002_022cf08c.players[lo&1].slots;
    int level=rows[hi].card.index*2+rows[hi].card.player;
    if (!func_ov002_021de588(self,lo,hi,0x40)) return 0;
    if (!func_0202e2a4(rows[hi].card.id)) {
     func_ov002_021e267c(self->side,self->id,0x21,(u16)(func_ov002_021c1008(lo,hi,1)*4+level*8));
    }
   }
  }
  return 0;
 }
 number=self->value>>3;
 side=(self->value>>2)&1;
 raw=func_ov002_021b939c(number);
 lo=(u8)raw;
 hi=(u8)((u16)raw>>8);
 {
  u16 index=raw>>16;
  switch(data_ov002_022ce1a8.state) {
  case 0x80:
   if (hi==15) {
    u16 value=data_ov002_022cf08c.players[lo&1].removedValues[index];
    if ((u8)value==0x40) {
     u8 flags=value>>8;
     u8 high=(flags&0xf0)>>4;
     u8 low=flags&15;
     side=(flags>>1)&1;
     { int bit=(flags>>2)&1;
      func_ov002_021d8384(lo,15,number,low&1,high,side,bit);
     }
     return 0x7f;
    }
   }
   return 0;
  case 0x7f:
   if (!func_0202e1e0(data_ov002_022cf08c.records[number].id)) {
    func_ov002_021de390(lo,hi,0,0);
    return 0;
   }
   if(lo!=side) {
    func_ov002_021e2ca4(lo,hi,0, !(data_ov002_022cf08c.players[lo&1].slots[hi].flags&1));
   }
   func_ov002_021e2ca4(lo,hi,0x15,0);
   return 0;
  }
 }
 return 0;
}
