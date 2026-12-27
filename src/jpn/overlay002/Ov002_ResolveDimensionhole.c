#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

struct Self { u16 id; u16 side:1, pad:11, mode:2, rest:2; char gap[16]; unsigned int value; };
struct Node;
struct node;

extern struct { char pad[0x5a8]; int state; } data_ov002_022ce1a8;
extern int Ov002_IsTargetStillThere(struct Node *self, int idx, int *out);
extern u16 Ov002_GetTargetSlot(struct node *arg0, int arg1);
extern int Ov002_EffectStillFitsSlot(int effect, int player, int slot);
extern int Ov002_RemoveSlotAndKeepEffects(void *self, int side, int index, int flags);
extern int Card_IsToken(int id);
extern int Ov002_GetSlotController(int self, int idx, int mode);
extern void Ov002_AddPlayerEffect(int player, int a, int b, int c);
extern unsigned int Ov002_FindCard(int copy);
extern void Ov002_QueueMoveCopyToSlotWithEffects(int a0,int a1,int a2,int a3,int a4,int a5,int a6);
extern int Card_IsMonster(int id);
extern int Ov002_DestroySlotByCardId(int arg0,int arg1,int arg2,int arg3);
extern void Ov002_QueueSetSlotFlag(int player,int slot,int bit,int enabled);
int Ov002_ResolveDimensionhole(struct Self *self) {
 int lo, hi;
 unsigned int raw;
 int number, side;
 if (self->mode == 0) {
  if (Ov002_IsTargetStillThere((struct Node *)self,0,0)) {
   raw=Ov002_GetTargetSlot((struct node *)self,0);
   lo=(u8)raw;
   hi=(u8)((u16)raw >> 8);
   if (Ov002_EffectStillFitsSlot((int)self,lo,hi)) {
    Ov002Slot *rows = data_ov002_022cf08c.players[lo&1].slots;
    int level=rows[hi].card.index*2+rows[hi].card.player;
    if (!Ov002_RemoveSlotAndKeepEffects(self,lo,hi,0x40)) return 0;
    if (!Card_IsToken(rows[hi].card.id)) {
     Ov002_AddPlayerEffect(self->side,self->id,0x21,(u16)(Ov002_GetSlotController(lo,hi,1)*4+level*8));
    }
   }
  }
  return 0;
 }
 number=self->value>>3;
 side=(self->value>>2)&1;
 raw=Ov002_FindCard(number);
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
      Ov002_QueueMoveCopyToSlotWithEffects(lo,REMOVED,number,low&1,high,side,bit);
     }
     return 0x7f;
    }
   }
   return 0;
  case 0x7f:
   if (!Card_IsMonster(data_ov002_022cf08c.records[number].id)) {
    Ov002_DestroySlotByCardId(lo,hi,0,0);
    return 0;
   }
   if(lo!=side) {
    Ov002_QueueSetSlotFlag(lo,hi,0, !(data_ov002_022cf08c.players[lo&1].slots[hi].flags&1));
   }
   Ov002_QueueSetSlotFlag(lo,hi,0x15,0);
   return 0;
  }
 }
 return 0;
}
