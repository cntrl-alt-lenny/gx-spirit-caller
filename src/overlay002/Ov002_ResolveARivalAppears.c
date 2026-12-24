#include "game/ov002_duel.h"

struct node { u16 id; u16 side:1; u16 rest:15; u16 pad[4]; u16 result; };
struct Node;
extern struct { char pad[0x5a8]; int mode; } data_ov002_022ce288;
extern int data_ov002_022cd744[];

extern int Ov002_IsTargetStillThere(struct Node *, int, int *);
extern u16 Ov002_GetTargetSlot(struct node *, int);
extern int func_ov002_0225764c(int, int, int);
extern int Ov002_GetSlotLevel(int player, int slot);
extern int func_ov002_022107b4(int, int, int);
extern void func_ov002_021ae400(int, int);
extern void func_ov002_022592ec(int);
extern int Ov002_IsTargetPicked(void);
extern void func_ov002_0227adb8(int side, void *p, int c, int d);
extern void Ov002_AiPickTarget(int, int, int (*)(int,int,int));
int Ov002_ResolveARivalAppears(struct node *self) {
 int v, lo, hi;
 switch (data_ov002_022ce288.mode) {
 case 0x80:
  if (Ov002_IsTargetStillThere((struct Node *)self,0,0)) {
   v=Ov002_GetTargetSlot(self,0);
   lo=v & 0xff;
   hi=((u16)v >> 8) & 0xff;
   if (func_ov002_0225764c((int)self,lo,hi)) {
    self->result=Ov002_GetSlotLevel(lo,hi);
    return 0x7f;
   }
  }
  return 0;
 case 0x7f:
  if (data_ov002_022cd744[self->side]==1) {
   Ov002_AiPickTarget(self->side,self->id,func_ov002_022107b4);
  } else {
   func_ov002_021ae400(self->side,0x11e);
   func_ov002_022592ec((int)func_ov002_022107b4);
  }
  return 0x7e;
 case 0x7e:
  if (!Ov002_IsTargetPicked()) return 0x7f;
  func_ov002_0227adb8(self->side,&data_ov002_022cf16c.players[self->side & 1].hand[data_ov002_022cf16c.selectedIndex],1,self->id << 16);
  return 0;
 }
 return 0;
}
