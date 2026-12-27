#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

struct node { u16 kind; u16 owner:1; u16 slot:5; u16 category:6; u16 mode:2; u16 rest:2; u16 unused:6; u16 number:9; u16 last:1; u16 low:8; u16 count:8; u16 arr8[5]; u16 f18; unsigned f20; };
struct Arg;
struct Node;

extern int data_ov002_022ce1a8[];

extern int Card_IsMonster(int id);
extern int Card_IsToken(int id);
extern int Ov002_FindCard(int copy);
extern int Ov002_FindFreeMonsterZone(int arg0);
extern int Ov002_GetSlotController(int self,int idx,int mode);
extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effect, int kind,
        unsigned short value);
extern void Ov002_QueueMoveCopyRemovedToGrave(unsigned arg0,unsigned arg1);
extern void Ov002_QueueMoveCopyToSlotWithEffects(int a0,int a1,int a2,int a3,int a4,int a5,int a6);
extern int Ov002_DestroySlotByCardId(int arg0,int arg1,int arg2,int arg3);
extern int Ov002_RemoveSlotAndKeepEffects(struct Arg *arg,int side,int index,int flags);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
extern void Ov002_QueueSetSlotFlag(int player,int slot,int bit,int enabled);
extern u16 Ov002_GetTargetSlot(struct node *arg0,int arg1);
extern int Ov002_IsTargetStillThere(struct Node *self,int idx,int *out);
extern int Ov002_EffectStillFitsSlot(int effect,int player,int slot);
int Ov002_ResolveDifferentDimensionGate(struct node *self) {
 int i;
 if (self->mode == 0) {
  int totals[2]={0,0};
  func_ov002_021e2a4c();
  for(i=0;i<self->count;i++) {
   if(Ov002_IsTargetStillThere((struct Node *)self,i,0)) {
    int pair=Ov002_GetTargetSlot(self,i);
    int side=(u8)pair;
    int slot=(u8)((u16)pair >> 8);
    if(Ov002_EffectStillFitsSlot((int)self,side,slot) && Ov002_RemoveSlotAndKeepEffects((struct Arg *)self,side,slot,0x2000)) {
     if(!Card_IsToken(data_ov002_022cf08c.players[side & 1].slots[slot].card.id)) {
      int a=data_ov002_022cf08c.players[side & 1].slots[slot].active;
      int b=data_ov002_022cf08c.players[side & 1].slots[slot].value;
      int c=Ov002_GetSlotController(side,slot,1);
      int number=data_ov002_022cf08c.players[side & 1].slots[slot].card.index*2+data_ov002_022cf08c.players[side & 1].slots[slot].card.player;
      totals[side]=(number << 3) + (c << 2) + (b << 1) + a;
     }
    }
   }
  }
  if(data_ov002_022cf08c.players[self->owner & 1].slots[self->slot].card.index*2+data_ov002_022cf08c.players[self->owner & 1].slots[self->slot].card.player == self->number) {
   int j; for(j=0;j<2;j++) Ov002_QueueAddSlotEffect(self->owner,self->slot,self->kind,3,(u16)totals[j]);
  }
  func_ov002_021e2b6c();
  return 0;
 }
 switch(data_ov002_022ce1a8[362]) {
 case 0x80:
  self->arr8[1]=0xffff;
  self->arr8[0]=self->arr8[1];
  for(i=0;i<2;i++) {
   int side=i ^ self->owner;
   int packed=(u16)(self->f20 >> ((1-side)*16));
   int number=packed >> 3;
   int flag=(packed >> 1)&1;
   int bit=packed&1;
   int pair=Ov002_FindCard(number);
   int slot=(u8)((u16)pair >> 8);
   u8 oldside=pair&255;
   if(slot==15) {
    self->arr8[side]=Ov002_FindFreeMonsterZone(side);
    { int index=self->arr8[side]; if(index==0xffff) Ov002_QueueMoveCopyRemovedToGrave(oldside,number);
    else Ov002_QueueMoveCopyToSlotWithEffects(oldside,REMOVED,number,side,index,bit,flag); }
   }
  }
  return 0x7f;
 case 0x7f:
  for(i=0;i<2;i++) {
   int side=i ^ self->owner;
   if(self->arr8[side]!=0xffff) {
    int packed=(u16)(self->f20 >> ((1-side)*16));
    int number=packed>>3;
    int flag=(packed>>2)&1;
    if(!Card_IsMonster(data_ov002_022cf08c.records[number].id)) Ov002_DestroySlotByCardId(side,self->arr8[side],0,self->kind);
    else if(side!=flag) { int index=self->arr8[side]; Ov002_QueueSetSlotFlag(side,index,0,!(data_ov002_022cf08c.players[side&1].slots[index].flags&1)); }
   }
  }
  return 0;
 }
 return 0;
}
