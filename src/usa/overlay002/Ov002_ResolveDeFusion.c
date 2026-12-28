#include "../game/ov002_chain.h"

/* Here targets 1 to 3 of the effect hold a card id, a copy and a number of materials. */

extern Ov002CardWord gOv002_CardListCards[];
extern int gOv002_PlayerTypes[];
extern u16 Ov002_GetTargetSlot(Ov002Effect *, int);
extern int Ov002_IsTargetStillThere(Ov002Effect *effect, int idx, int *out);
extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_ReturnSlotToDeck(Ov002Effect *effect, int player, int slot);
extern int Ov002_PassesRevivalMarkCheck(Ov002CardWord *);
extern int Ov002_GetFusionMaterialCount(int fusionId);
extern int Ov002_ListCards(int player, int card, int filter);
extern int Ov002_CheckFusionMaterialArray(int, int, Ov002CardWord *);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern int Ov002_FindInGrave(int player, int copy);
extern int Ov002_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex);
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_AskYesNo(int text);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_StartSpecialSummonAskPosition(int player, Ov002CardWord *card, int faceUp, int sourceAndFlags);
extern void Ov002_EndEventGroup(void);
int Ov002_ResolveDeFusion(Ov002Effect *self) {
 int lo, hi;
 int raw = Ov002_GetTargetSlot(self, 0);
 lo = (u8)raw;
 hi = (u8)((u16)raw >> 8);
 if (self->effectNegated) return 0;
 switch (EFFECTS.resolveResult) {
 case 0x80: {
  Ov002Slot *row;
  int required;
  if (!Ov002_IsTargetStillThere(self,0,0)) return 0;
  if (!Ov002_EffectStillFitsSlot(self,lo,hi)) return 0;
  row = gOv002_Duel.players[lo & 1].slots;
  self->targets[1] = row[hi].card.id;
  self->targets[2] = row[hi].card.index * 2 + row[hi].card.player;
  Ov002_ReturnSlotToDeck(self,lo,hi);
  if (!Ov002_PassesRevivalMarkCheck(&row[hi].card)) return 0;
  required = Ov002_GetFusionMaterialCount(self->targets[1]);
  self->targets[3] = Ov002_ListCards(self->player,self->id,self->targets[2]);
  if (self->targets[3] < required) return 0;
  if (!Ov002_CheckFusionMaterialArray(self->targets[1],self->targets[3],gOv002_CardListCards)) return 0;
  if (Ov002_CountActiveCards(0x159d)) {
   if (!Ov002_CountActiveCardsOf(self->player,0x158b,-1)) return 0;
  }
  return 0x7f;
 }
 case 0x7f: {
  int i;
  int count = self->targets[3];
  Ov002CardWord *p;
  i=0;
  if (count > 0) {
  p = gOv002_CardListCards;
  do {
   int graveIndex = Ov002_FindInGrave(self->player,p->index*2+p->player);
   if (!Ov002_CanSpecialSummonFromGrave(self->player,self->player,graveIndex)) return 0;
   i++;
   p++;
  } while (i<count);
  }
  if (!Ov002_CanSpecialSummon(self->player)) return 0;
  if (Ov002_CountFreeMonsterZones(self->player)<count) return 0;
  if (gOv002_PlayerTypes[self->player]==1) gOv002_Duel.dialogResult=1;
  else Ov002_AskYesNo(0x59);
  return 0x7d;
 }
 case 0x7d:
  if (!gOv002_Duel.dialogResult) return 0;
  EFFECTS.targetIndex=0;
  Ov002_BeginEventGroup();
  return 0x7c;
 case 0x7c: {
  int count=self->targets[3];
  Ov002_StartSpecialSummonAskPosition(self->player,&gOv002_CardListCards[EFFECTS.targetIndex],1,0);
  EFFECTS.targetIndex++;
  return EFFECTS.targetIndex<count ? 0x7c : 0x7b;
 }
 case 0x7b: Ov002_EndEventGroup(); return 0;
 default: return 0;
 }
}
