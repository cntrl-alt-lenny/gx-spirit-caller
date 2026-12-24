#include "../game/ov002_duel.h"

typedef struct Card {
 u16 id;
 u16 side:1; u16 index:5; u16 unused:10;
 u16 flag0:2; u16 disabled:1; u16 flags:13;
} Card;
extern char data_ov002_022ce1a8[];
extern int data_ov002_022cd664[];

extern int Card_GetName(int);
extern void func_ov002_021ae320(int,int);
extern int Ov002_AskYesNo(int);
extern int func_ov002_021ae584(int);
extern void Ov002_OpenCardList(int,int,int,int);
extern int *Ov002_GetChosenListCard(void);
extern unsigned int Ov002_Random(unsigned int);
extern int Ov002_GetSlotAttack(int,int);
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_AddDeckCardToHand(int a, int b);
extern int Ov002_CountSlotsWhere(void *self, int (*fn)());
extern int Ov002_DestroySlots(int,int);
extern void func_ov002_021dea38(int,int);
extern int Ov002_DealEffectDamage(Card *,int,int);
extern void Ov002_QueueDeckShuffle(int);
extern int func_ov002_02210b00(void *,int,int);
extern int Ov002_ListCards(int,int,int);
extern int Ov002_CountListableCards(void *,int,int);
extern void Ov002_StartSlotSelection(int,int,int);
extern int Ov002_IsTargetPicked(void);
extern void func_ov002_0226b13c(int,int,int,int);
extern void func_ov002_0227acc8(int side, void *p, int c, int d);
extern void Ov002_FormatText(char *,int,int);
int Ov002_ResolveTimeWizard(Card *self) {
 char buf2[256],buf1[256],buf0[256];
 int i,sum;
 if(self->disabled) return 0;
 switch(*(int *)(data_ov002_022ce1a8+0x5a8)) {
 case 0x80:
  if(data_ov002_022cd664[self->side]==1) data_ov002_022cf08c.dialogResult=Ov002_Random(2);
  else func_ov002_021ae584(0x38);
  return 0x7f;
 case 0x7f:
  func_ov002_0226b13c(self->side,self->index,1,data_ov002_022cf08c.dialogResult);
  return 0x7e;
 case 0x7e:
  if(data_ov002_022cf08c.replyValues[1]) {
   Ov002_DestroySlots((int)self,0x1f << ((1-self->side)*16));
   if(Ov002_CountListableCards(self->side,self->id,0)>0 && Ov002_CanSpecialSummon(self->side) && Ov002_CountSlotsWhere(self,func_ov002_02210b00)) return 0x78;
  } else {
   sum=0;
   for(i=0;i<5;i++) {
    if(data_ov002_022cf08c.players[self->side & 1].slots[i].card.id) sum+=Ov002_GetSlotAttack(self->side,i);
   }
   Ov002_DestroySlots((int)self,0x1f << (self->side*16));
   Ov002_DealEffectDamage(self,self->side,sum>>1);
  }
  return 10;
 case 0x78:
  if(data_ov002_022cd664[self->side]==1) data_ov002_022cf08c.dialogResult=0;
  else {
   Ov002_FormatText(buf1,0x39,Card_GetName(0xfc9));
   Ov002_FormatText(buf2,(int)buf1,Card_GetName(0x146e));
   Ov002_AskYesNo((int)buf2);
  }
  return 0x77;
 case 0x77:
  if(data_ov002_022cf08c.dialogResult==0) return 10;
  Ov002_FormatText(buf0,0x13,Card_GetName(0xfc9));
  func_ov002_021ae320(self->side,(int)buf0);
  Ov002_StartSlotSelection(self->side,1,(int)func_ov002_02210b00);
  return 0x6d;
 case 0x6d:
  if(Ov002_IsTargetPicked()==0) return 0x77;
  func_ov002_021dea38(data_ov002_022cf08c.selectedPlayer,data_ov002_022cf08c.selectedArea+data_ov002_022cf08c.selectedIndex);
  return 0x64;
 case 0x64:
  Ov002_OpenCardList(self->side,6,self->id,0); return 0x63;
 case 0x63:
  func_ov002_0227acc8(self->side,Ov002_GetChosenListCard(),1,1); return 0x61;
 case 0x61:
  if(Ov002_ListCards(self->side,0x146e,0)<=0) return 10;
  func_ov002_021ae320(self->side,0x3c); return 0x60;
 case 0x60:
  Ov002_OpenCardList(self->side,6,0x146e,0); return 0x5f;
 case 0x5f:
  if(Ov002_AddDeckCardToHand(self->side,Ov002_GetChosenListCard())) Ov002_QueueDeckShuffle(self->side);
  return 10;
 }
 return 0;
}
