#include "../game/ov002_duel.h"

struct Card { u16 id; u16 side:1; u16 slot:5; u16 rest:6; u16 state:2; u16 top:2; u16 pad:2; u16 blocked:1; u16 pad2:3; u16 number:9; u16 end:1; };
struct Packed { unsigned low:13; unsigned flag:1; unsigned middle:8; unsigned index:8; unsigned high:2; };
struct State { char pad[0x5a8]; int mode; };
extern struct State data_ov002_022ce1a8;

extern void func_ov002_021ae320(int a,int b);
extern void Ov002_OpenCardList(int player,int phase,int card,int arg);
extern int *Ov002_GetChosenListCard(void);
extern int func_ov002_021afac0(void);
extern int Ov002_SlotHasEffectValue(int arg0,int arg1,int arg2,int arg3);
extern int Ov002_FindFreeSpellZone(int self);
extern void Ov002_QueueCommand(u16 a0,u16 a1,u16 a2,u16 a3);
extern void Ov002_QueueMoveCopyToSlot(int arg0,int arg1,int arg2,int arg3,int arg4,int arg5,int arg6);
extern void Ov002_QueueSetSlotCounter(int flag,int arg1,int arg2);
extern void Ov002_QueueShowCardEffect(int arg0,int arg1);
extern int Ov002_DealEffectDamage(struct Card *card,int side,int amount);
extern int Ov002_PlaceDeckCardById(int side,int id,int dest);
extern void Ov002_QueueSetHandOpen(int self_thing,int arg1);
extern void Ov002_QueueDeckShuffle(int arg0);
extern int Ov002_ListCards(int ctx,int card_id,int arg2);
extern void func_ov002_0226af64(int arg0);
int Ov002_ResolveDestinyBoard(struct Card *self) {
 int side=self->side, slot=self->slot;
 int dest=Ov002_FindFreeSpellZone(side);
 int kind=data_ov002_022cf08c.players[side&1].slots[slot].counter;
 int id, value;
 struct Packed *p;
 if(self->blocked) return 0;
 if(self->number != data_ov002_022cf08c.players[self->side&1].slots[self->slot].card.index*2+data_ov002_022cf08c.players[self->side&1].slots[self->slot].card.player) return 0;
 if(self->state==0) {
  Ov002_QueueCommand((u16)((self->side?0x8000:0)|0x5f),0,self->slot,0);
  return 0;
 }
 switch(kind) {
 case 0:id=0x1497;break;
 case 1:id=0x1498;break;
 case 2:id=0x1499;break;
 case 3:id=0x149a;break;
 default:return 0;
 }
 switch(data_ov002_022ce1a8.mode) {
 case 0x80:
  if(Ov002_ListCards(self->side,self->id,id)==0) {
   func_ov002_021ae320(self->side,0xd);return 0x78;
  } else { func_ov002_021ae320(side,0xf6);return 0x7f; }
 case 0x7f:Ov002_OpenCardList(self->side,6,self->id,id);return 0x7e;
 case 0x7e:
  switch(func_ov002_021afac0()) {case 0xb:return 0x7d;case 0xd:return 0x7c;default:return 0;}
 case 0x7d:
  p=(struct Packed *)Ov002_GetChosenListCard();
  value=((struct Packed *)Ov002_GetChosenListCard())->index*2+p->flag;
  Ov002_QueueSetSlotCounter(side,slot,kind+1);
  Ov002_QueueMoveCopyToSlot(side,0xb,value,side,dest,1,0);
  Ov002_QueueCommand((u16)((side?0x8000:0)|0x5f),(u16)(kind+1),(u16)dest,0);
  if(Ov002_SlotHasEffectValue(side,0xb,0x1379,value)) {
   Ov002_QueueShowCardEffect(side,0x1379);
   Ov002_DealEffectDamage(self,side,0x7d0);
  }
  if(kind!=3) Ov002_QueueDeckShuffle(side);
  return 0;
 case 0x7c:
  Ov002_QueueSetSlotCounter(side,slot,kind+1);
  Ov002_PlaceDeckCardById(side,(u16)id,dest);
  Ov002_QueueCommand((u16)((side?0x8000:0)|0x5f),(u16)(kind+1),(u16)dest,0);
  if(kind!=3)Ov002_QueueDeckShuffle(side);
  return 0;
 case 0x78:Ov002_QueueSetHandOpen(side,1);return 0x77;
 case 0x77:func_ov002_0226af64(1-side);return 0x76;
 case 0x76:Ov002_QueueSetHandOpen(side,0);return 0x64;
 case 0x64:Ov002_QueueDeckShuffle(side);return 0;
 }
 return 0;
}
