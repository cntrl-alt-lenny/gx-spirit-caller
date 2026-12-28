#include "game/ov002_choice_ids.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"

extern struct { char pad[0x5a8]; int mode; } gOv002_Chain;
extern int gOv002_PlayerTypes[];

extern int Ov002_IsTargetStillThere(Ov002Effect *effect, int index, int *location);
extern u16 Ov002_GetTargetSlot(Ov002Effect *, int);
extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_GetSlotLevel(int player, int slot);
extern int Ov002_GetOwnListableHandAction(int a, int b, int c);
extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_StartKind7LocalSelection(Ov002AiFilter filter);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_StartSpecialSummonAskPosition(int player, Ov002CardWord *card, int faceUp, int sourceAndFlags);
extern void Ov002_AiPickTarget(int player, int policy, Ov002AiFilter filter);
int Ov002_ResolveARivalAppears(Ov002Effect *self) {
 int v, lo, hi;
 switch (gOv002_Chain.mode) {
 case 0x80:
  if (Ov002_IsTargetStillThere(self,0,0)) {
   v=Ov002_GetTargetSlot(self,0);
   lo=v & 0xff;
   hi=((u16)v >> 8) & 0xff;
   if (Ov002_EffectStillFitsSlot(self,lo,hi)) {
    self->targets[2]=Ov002_GetSlotLevel(lo,hi);
    return 0x7f;
   }
  }
  return 0;
 case 0x7f:
  if (gOv002_PlayerTypes[self->player]==1) {
   Ov002_AiPickTarget(self->player,self->id,Ov002_GetOwnListableHandAction);
  } else {
   Ov002_ShowPrompt(self->player,MSG_SUMMON_FROM_HAND);
   Ov002_StartKind7LocalSelection(Ov002_GetOwnListableHandAction);
  }
  return 0x7e;
 case 0x7e:
  if (!Ov002_IsTargetPicked()) return 0x7f;
  Ov002_StartSpecialSummonAskPosition(self->player,&gOv002_Duel.players[self->player & 1].hand[gOv002_Duel.selectedIndex],1,self->id << 16);
  return 0;
 }
 return 0;
}
