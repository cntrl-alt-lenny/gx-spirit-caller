#include "../game/ov002_duel.h"

struct Node; struct node;
struct Self { u16 id; u16 side:1; u16 slot:5; u16 rest2:10; u16 a:2; u16 blocked:1; u16 rest4:13; u16 f6; u16 f8; u16 f10; u16 f12; };
struct State { char pad[0x5a8]; int state; };
extern struct State data_ov002_022ce1a8;

extern int Ov002_IsTargetStillThere(struct Node *self,int idx,int *out);
extern u16 Ov002_GetTargetSlot(struct node *self,int idx);
extern int Ov002_IsEquipCardAt(int player,int slot,int id);
extern int Ov002_GetSlotLinkKind(int player,int slot,int sourcePlayer,int sourceSlot);
extern int Ov002_CanRetargetEquip(int player,int slot,int targetPlayer,int targetSlot);
extern void Ov002_ChangeEquipTarget(int arg0,int arg1);
extern int Ov002_DestroySlots(int a,int b);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
int Ov002_ResolveCollectedPower(struct Self *self,struct Self *other) {
 int pair,lo,hi,i,side,j;
 if(self->blocked) return 0;
 if(Ov002_IsTargetStillThere((struct Node *)self,0,0)) {
  pair=Ov002_GetTargetSlot((struct node *)self,0);
  lo=pair&0xff;
  hi=((int)(u16)pair>>8)&0xff;
  switch(data_ov002_022ce1a8.state) {
  case 0x80:
   self->f10=0; self->f12=0;
   func_ov002_021e2a4c();
   return 0x7f;
  case 0x7f:
   for(i=0;i<2;i++) {
    side=data_ov002_022cf08c.turnPlayer^i;
    for(j=5;j<10;j++) {
     if(data_ov002_022cf08c.players[side&1].slots[j].card.id && Ov002_IsEquipCardAt(side,j,data_ov002_022cf08c.players[side&1].slots[j].card.id) && !Ov002_GetSlotLinkKind(lo,hi,side,j)) {
      if(Ov002_CanRetargetEquip(side,j,lo,hi)) {
       unsigned flags=data_ov002_022cf08c.players[side&1].slots[j].flags;
       if(((flags>>1)|(flags>>2))&1) {
        if(side==other->side && j==other->slot) other->f8=self->f8;
       } else {
        Ov002_ChangeEquipTarget((u16)((u8)side|((u8)j<<8)),pair & 0xffff);
        return 0x7f;
       }
      } else (&self->f10)[side]|=1<<j;
     }
    }
   }
   return 0x7e;
  case 0x7e:
   Ov002_DestroySlots((int)self,self->f10|(self->f12<<16));
   func_ov002_021e2b6c();
   return 0;
  }
 }
 return 0;
}
