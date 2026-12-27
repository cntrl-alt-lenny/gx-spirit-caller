#include "game/ov002_choice_ids.h"
#include "../game/ov002_duel.h"

struct Self { u16 id; u16 side:1; u16 rest:15; u16 f4, f6, index, count; };
struct State { char pad[0x5a8]; int phase, total; };
extern struct State data_ov002_022ce1a8;

extern int data_ov002_022cd664[];
extern void Ov002_ShowPrompt(int player, int text);
extern int Ov002_AskYesNo(int text);
extern void Ov002_OpenCardList(int player,int mode,int card,int filter);
extern u32 *Ov002_GetListCardByOrder(int order);
extern u32 Ov002_CountSetBits(u32 bits);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_DestroySlots(int a,int b);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
extern int Ov002_ListCards(int player,int card,int filter);
extern int Ov002_GetFittingSlots(void *effect);
extern void func_ov002_0227acc8(int player, void *card, int faceUp, int sourceAndFlags);
int Ov002_ResolveBigWaveSmallWave(struct Self *self) {
 int n;
 switch(data_ov002_022ce1a8.phase) {
 case 0x80:
  n=Ov002_GetFittingSlots(self);
  n=Ov002_CountSetBits(n & Ov002_DestroySlots((int)self,n));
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
   if(data_ov002_022cd664[self->side]==1) data_ov002_022cf08c.dialogResult=1;
   else Ov002_AskYesNo(0x2f);
   return 0x7e;
  }
  Ov002_ShowPrompt(self->side,MSG_NO_SUMMON);
  return 0;
 case 0x7e:
  if(data_ov002_022cf08c.dialogResult==0) return 0;
  Ov002_ShowPrompt(self->side,MSG_SUMMON_MONSTERS);
  return 0x7d;
 case 0x7d:
  Ov002_OpenCardList(self->side,(self->count>=0x20?0x20:self->count)+LIST_ADJUSTED_BASE,self->id,0);
  return 0x7c;
 case 0x7c:
  func_ov002_021e2a4c();
  data_ov002_022ce1a8.total=data_ov002_022cf08c.dialogResult;
  self->index=0;
 case 0x7b:
  if(self->index<data_ov002_022ce1a8.total) {
   u32 *p=Ov002_GetListCardByOrder(self->index+1);
   func_ov002_0227acc8(self->side,p,1,self->id<<16);
   self->index++;
   return 0x7b;
  }
  func_ov002_021e2b6c();
  return 0;
 }
 return 0;
}
