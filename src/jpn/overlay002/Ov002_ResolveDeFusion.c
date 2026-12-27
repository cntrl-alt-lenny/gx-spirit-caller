#include "../game/ov002_duel.h"

struct Self { u16 id; u16 side:1, rest:15; u16 pad:2, blocked:1, rest4:13; u16 gap[2]; u16 card, value, count; };
struct node; struct Node;
struct State { char pad[0x5a8]; int state, count; };
extern struct State data_ov002_022ce1a8;

extern int data_ov002_022cdba8[];
extern int data_ov002_022cd664[];
extern u16 Ov002_GetTargetSlot(struct node *, int);
extern int Ov002_IsTargetStillThere(struct Node *self, int idx, int *out);
extern int Ov002_EffectStillFitsSlot(int effect, int player, int slot);
extern int Ov002_ReturnSlotToDeck(int, int, int);
extern int func_ov002_021b9ac0(Ov002CardWord *);
extern int Ov002_GetFusionMaterialCount(int fusionId);
extern int Ov002_ListCards(int player, int card, int filter);
extern int Ov002_CheckFusionMaterialArray(int, int, int *);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern int Ov002_FindInGrave(int player, int copy);
extern int func_ov002_021c3304(int player, int gravePlayer, int graveIndex);
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_CountFreeMonsterZones(int);
extern int Ov002_AskYesNo(int text);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_0227acc8(int player, void *card, int faceUp, int sourceAndFlags);
extern void func_ov002_021e2b6c(void);
int Ov002_ResolveDeFusion(struct Self *self) {
 int lo, hi;
 int raw = Ov002_GetTargetSlot((struct node *)self, 0);
 lo = (u8)raw;
 hi = (u8)((u16)raw >> 8);
 if (self->blocked) return 0;
 switch (data_ov002_022ce1a8.state) {
 case 0x80: {
  Ov002Slot *row;
  int required;
  if (!Ov002_IsTargetStillThere((struct Node *)self,0,0)) return 0;
  if (!Ov002_EffectStillFitsSlot((int)self,lo,hi)) return 0;
  row = data_ov002_022cf08c.players[lo & 1].slots;
  self->card = row[hi].card.id;
  self->value = row[hi].card.index * 2 + row[hi].card.player;
  Ov002_ReturnSlotToDeck((int)self,lo,hi);
  if (!func_ov002_021b9ac0(&row[hi].card)) return 0;
  required = Ov002_GetFusionMaterialCount(self->card);
  self->count = Ov002_ListCards(self->side,self->id,self->value);
  if (self->count < required) return 0;
  if (!Ov002_CheckFusionMaterialArray(self->card,self->count,data_ov002_022cdba8)) return 0;
  if (Ov002_CountActiveCards(0x159d)) {
   if (!Ov002_CountActiveCardsOf(self->side,0x158b,-1)) return 0;
  }
  return 0x7f;
 }
 case 0x7f: {
  int i;
  int count = self->count;
  Ov002Slot *p;
  i=0;
  if (count > 0) {
  p = (Ov002Slot *)data_ov002_022cdba8;
  do {
   int graveIndex = Ov002_FindInGrave(self->side,p->card.index*2+p->card.player);
   if (!func_ov002_021c3304(self->side,self->side,graveIndex)) return 0;
   i++;
   p=(Ov002Slot *)((char *)p+4);
  } while (i<count);
  }
  if (!Ov002_CanSpecialSummon(self->side)) return 0;
  if (Ov002_CountFreeMonsterZones(self->side)<count) return 0;
  if (data_ov002_022cd664[self->side]==1) data_ov002_022cf08c.dialogResult=1;
  else Ov002_AskYesNo(0x59);
  return 0x7d;
 }
 case 0x7d:
  if (!data_ov002_022cf08c.dialogResult) return 0;
  data_ov002_022ce1a8.count=0;
  func_ov002_021e2a4c();
  return 0x7c;
 case 0x7c: {
  int count=self->count;
  func_ov002_0227acc8(self->side,&data_ov002_022cdba8[data_ov002_022ce1a8.count],1,0);
  data_ov002_022ce1a8.count++;
  return data_ov002_022ce1a8.count<count ? 0x7c : 0x7b;
 }
 case 0x7b: func_ov002_021e2b6c(); return 0;
 default: return 0;
 }
}
