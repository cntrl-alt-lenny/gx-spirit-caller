struct Ov002CardWord;
#include "game/ov002_choice_ids.h"
#include "../game/ov002_chain.h"

/* An Ov002Effect: index and count are its first two targets. */
struct Self { u16 id; u16 side:1; u16 rest:15; u16 f4, f6, index, count; };

extern int gOv002_PlayerTypes[];
extern void Ov002_ShowPrompt(int player, int text);
extern int Ov002_AskYesNo(int text);
extern void Ov002_OpenCardList(int player,int mode,int card,int filter);
struct Ov002CardWord;
extern struct Ov002CardWord *Ov002_GetListCardByOrder(int order);
extern u32 Ov002_CountSetBits(u32 bits);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_DestroySlots(Ov002Effect *effect, int mask);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern int Ov002_ListCards(int player,int card,int filter);
extern int Ov002_GetFittingSlots(void *effect);
extern void Ov002_StartSpecialSummonAskPosition(int player, struct Ov002CardWord *card, int faceUp, int sourceAndFlags);
int Ov002_ResolveBigWaveSmallWave(struct Self *self) {
 int n;
 switch(EFFECTS.resolveResult) {
 case 0x80:
  n=Ov002_GetFittingSlots(self);
  n=Ov002_CountSetBits(n & Ov002_DestroySlots((Ov002Effect *)self,n));
  if(n==0) return 0;
  if(Ov002_CanSpecialSummon(self->side)==0) return 0;
  self->count=n;
  return 0x7f;
 case 0x7f:
  n=Ov002_ListCards(self->side,self->id,0);
  if(n>=Ov002_CountFreeMonsterZones(self->side)) n=Ov002_CountFreeMonsterZones(self->side);
  if(n!=0) {
   int count=self->count;
   if(count>=n) count=n;
   self->count=count;
   if(gOv002_PlayerTypes[self->side]==1) gOv002_Duel.dialogResult=1;
   else Ov002_AskYesNo(0x2f);
   return 0x7e;
  }
  Ov002_ShowPrompt(self->side,MSG_NO_SUMMON);
  return 0;
 case 0x7e:
  if(gOv002_Duel.dialogResult==0) return 0;
  Ov002_ShowPrompt(self->side,MSG_SUMMON_MONSTERS);
  return 0x7d;
 case 0x7d:
  Ov002_OpenCardList(self->side,(self->count>=0x20?0x20:self->count)+LIST_ADJUSTED_BASE,self->id,0);
  return 0x7c;
 case 0x7c:
  Ov002_BeginEventGroup();
  EFFECTS.targetIndex=gOv002_Duel.dialogResult;
  self->index=0;
 case 0x7b:
  if(self->index<EFFECTS.targetIndex) {
   struct Ov002CardWord *p=Ov002_GetListCardByOrder(self->index+1);
   Ov002_StartSpecialSummonAskPosition(self->side,p,1,self->id<<16);
   self->index++;
   return 0x7b;
  }
  Ov002_EndEventGroup();
  return 0;
 }
 return 0;
}
