#include "game/ov002_choice_ids.h"
#include "../game/ov002_duel.h"

typedef struct Card {
 u16 id;
 u16 side:1; u16 index:5; u16 unused:10;
 u16 flag0:2; u16 disabled:1; u16 flags:13;
} Card;
extern char data_ov002_022ce1a8[];
extern int data_ov002_022cd664[];

extern char *Card_GetName(int id);
extern void Ov002_ShowPrompt(int player,int text);
extern int Ov002_AskYesNo(int text);
extern int Ov002_AskForCoinChoice(int text);
extern void Ov002_OpenCardList(int player,int mode,int card,int filter);
extern int *Ov002_GetChosenListCard(void);
extern unsigned int Ov002_Random(unsigned int upperBound);
extern int Ov002_GetSlotAttack(int,int);
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_AddDeckCardToHand(int a, void *b);
extern int Ov002_CountSlotsWhere(void *effect, int (*test)());
extern int Ov002_DestroySlots(int,int);
extern void func_ov002_021dea38(int,int);
extern int Ov002_DealEffectDamage(Card *card,int side,int amount);
extern void Ov002_QueueDeckShuffle(int player);
extern int Ov002_FitsDarkMagicianTribute(void *r0arg,int,int);
extern int Ov002_ListCards(int player,int card,int filter);
extern int Ov002_CountListableCards(int player,int card,int filter);
extern void Ov002_StartSlotSelection(int player,int selectionCard,int filter);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_RequestCoinToss(int player,int slot,int count,int prediction);
extern void func_ov002_0227acc8(int player, void *card, int faceUp, int sourceAndFlags);
extern void Ov002_FormatText(char *destination,int format, const char *replacement);
int Ov002_ResolveTimeWizard(Card *self) {
 char buf2[256],buf1[256],buf0[256];
 int i,sum;
 if(self->disabled) return 0;
 switch(*(int *)(data_ov002_022ce1a8+0x5a8)) {
 case 0x80:
  if(data_ov002_022cd664[self->side]==1) data_ov002_022cf08c.dialogResult=Ov002_Random(2);
  else Ov002_AskForCoinChoice(0x38);
  return 0x7f;
 case 0x7f:
  Ov002_RequestCoinToss(self->side,self->index,1,data_ov002_022cf08c.dialogResult);
  return 0x7e;
 case 0x7e:
  if(data_ov002_022cf08c.replyValues[1]) {
   Ov002_DestroySlots((int)self,0x1f << ((1-self->side)*16));
   if(Ov002_CountListableCards(self->side,self->id,0)>0 && Ov002_CanSpecialSummon(self->side) && Ov002_CountSlotsWhere(self,Ov002_FitsDarkMagicianTribute)) return 0x78;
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
  Ov002_ShowPrompt(self->side,(int)buf0);
  Ov002_StartSlotSelection(self->side,1,(int)Ov002_FitsDarkMagicianTribute);
  return 0x6d;
 case 0x6d:
  if(Ov002_IsTargetPicked()==0) return 0x77;
  func_ov002_021dea38(data_ov002_022cf08c.selectedPlayer,data_ov002_022cf08c.selectedArea+data_ov002_022cf08c.selectedIndex);
  return 0x64;
 case 0x64:
  Ov002_OpenCardList(self->side,LIST_CHOOSE_ONE,self->id,0); return 0x63;
 case 0x63:
  func_ov002_0227acc8(self->side,Ov002_GetChosenListCard(),1,1); return 0x61;
 case 0x61:
  if(Ov002_ListCards(self->side,0x146e,0)<=0) return 10;
  Ov002_ShowPrompt(self->side,0x3c); return 0x60;
 case 0x60:
  Ov002_OpenCardList(self->side,LIST_CHOOSE_ONE,0x146e,0); return 0x5f;
 case 0x5f:
  if(Ov002_AddDeckCardToHand(self->side,Ov002_GetChosenListCard())) Ov002_QueueDeckShuffle(self->side);
  return 10;
 }
 return 0;
}
