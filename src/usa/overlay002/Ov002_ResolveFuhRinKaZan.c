#include "game/ov002_choice_ids.h"
#include "../game/ov002_chain.h"

struct Ov002Self { u16 a; u16 b0:1; u16 pad:15; };

extern int gOv002_PlayerTypes[];
extern int Ov002_FitsSlotDestroyOpposingMonsters(Ov002Effect *effect, int player, int slot);
extern int Ov002_FitsSlotDestroyOpposingSpellTraps(Ov002Effect *effect, int player, int slot);
extern int Ov002_CountSlotsWhere(void *effect, Ov002SlotTest test);
extern int Ov002_DrawCards(int player, int count);
extern u32 Ov002_GetSlotMaskWhere(void *effect, Ov002SlotTest test);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern int Ov002_DestroySlots(Ov002Effect *effect, int mask);
extern void Ov002_RequestRandomDiscard(int player, int opposingEffect, int count);
extern void Ov002_RequestShowSelection(int player, int effectId, int selection);
extern int Ov002_GetEffectOptionMessage(int id, int index);
extern int Ov002_AskFromFourOptions(int text, int first, int second, int third, int fourth,
        u32 flags);
int Ov002_ResolveFuhRinKaZan(struct Ov002Self *self) {
 int mask, side, i;
 int a,b,c,d;
 switch (EFFECTS.resolveResult) {
 case 0x80:
  mask=0;
  if (Ov002_CountSlotsWhere(self, Ov002_FitsSlotDestroyOpposingMonsters)) mask |= 1;
  if (Ov002_CountSlotsWhere(self, Ov002_FitsSlotDestroyOpposingSpellTraps)) mask |= 2;
  side=self->b0;
  if (gOv002_Duel.players[(1-side)&1].handCount) mask |= 4;
  if (gOv002_Duel.players[side&1].deckCount >= 2) {
   if (gOv002_Duel.phase == 0 || Ov002_CountActiveCardsOf(1-side,0x178b,-1)==0) mask |= 8;
  }
  if (!mask) return 0;
  if (gOv002_PlayerTypes[self->b0] == 1) {
   for(i=0;i<4;i++) if (mask & (1<<i)) break;
   gOv002_Duel.dialogResult=i;
  } else {
   a=Ov002_GetEffectOptionMessage(self->a,0);
   b=Ov002_GetEffectOptionMessage(self->a,1);
   c=Ov002_GetEffectOptionMessage(self->a,2);
   d=Ov002_GetEffectOptionMessage(self->a,3);
   Ov002_AskFromFourOptions(MSG_CHOOSE_EFFECT,a,b,c,d,mask);
  }
  return 0x7f;
 case 0x7f:
  EFFECTS.targetIndex=gOv002_Duel.dialogResult;
  Ov002_RequestShowSelection(1-self->b0,self->a,gOv002_Duel.dialogResult);
  return 0x7e;
 case 0x7e:
  switch(EFFECTS.targetIndex) {
  case 0: Ov002_DestroySlots((Ov002Effect *)self,Ov002_GetSlotMaskWhere(self,Ov002_FitsSlotDestroyOpposingMonsters)); break;
  case 1: Ov002_DestroySlots((Ov002Effect *)self,Ov002_GetSlotMaskWhere(self,Ov002_FitsSlotDestroyOpposingSpellTraps)); break;
  case 2: Ov002_RequestRandomDiscard(1-self->b0,1,2); break;
  case 3: Ov002_DrawCards(self->b0,2); break;
  }
  return 0;
 }
 return 0;
}
