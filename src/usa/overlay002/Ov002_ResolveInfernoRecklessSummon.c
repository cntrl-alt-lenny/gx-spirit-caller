#include "../game/ov002_duel.h"
struct Ov002CardWord;
#include "../game/ov002_effect.h"

/* Here target 1 of the effect holds a card id, 2 and 3 one card id for each side, 4 a count. */
typedef unsigned char u8;
extern struct { char pad[0x5a8]; int state, side, index; } gOv002_Chain;
extern struct { char pad[0xd94]; u32 cur; } data_ov002_022d008c;
extern struct { char pad[0xb0]; u16 value; } gOv002_DuelRequestAndReply;
extern char gOv002_Duel_SlotActive[];
extern Ov002CardWord gOv002_CardListCards[];
extern int Card_GetDeckLimit(int id);
extern int Card_IsMonster(int id);
extern int Card_IsSpecialSummonOnly(int card);
extern int Card_CanSpecialSummonByEffect(int a);
extern u32 Ov002_FindCard(u32 copy);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_CountOwnedOnFieldAndInGrave(int player, int id);
extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_CanSpecialSummon(int player);
extern void Ov002_SendHandCardToGrave(int player, void *card, int flags);
extern void Ov002_QueueShowTargetSlot(int player, int area);
extern void Ov002_SendDeckCardsToGraveOrRemoveById(int player, int id, int all, int flag);
extern void Ov002_QueueSetHandOpen(int player, int open);
extern void Ov002_QueueDeckShuffle(int player);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern u16 Ov002_GetTargetSlot(Ov002Effect *effect, int index);
extern int Ov002_IsTargetStillThere(Ov002Effect *effect, int index, int *location);
extern int Ov002_ListCards(int player, int card, int filter);
extern void Ov002_RequestChooseEffectTarget(int player, int effectId, int value);
extern void Ov002_RequestShowOtherDeck(int player);

extern void Ov002_RequestCardPromptWithValue(int player, int effectId, int value);
extern int Ov002_FilterInfernoRecklessSummonMonster(int player, int area, int index);
extern void Ov002_StartSpecialSummon(int player, struct Ov002CardWord *card, int faceUp, int position, unsigned int sourceAndFlags);
int Ov002_ResolveInfernoRecklessSummon(Ov002Effect *self) {
 int n = gOv002_Chain.side;
 int player = n ^ self->player;
 switch (gOv002_Chain.state) {
 case 0x80:
  self->targets[2] = 0;
  self->targets[3] = 0;
  if (Ov002_CanSpecialSummon(1-self->player) && Ov002_CountFreeMonsterZones(1-self->player)) {
   int i;
   data_ov002_022d008c.cur = 1-self->player;
   for (i=0;i<=4;i++) {
    if (Ov002_FilterInfernoRecklessSummonMonster(1-self->player,i,0)) {
     Ov002_RequestChooseEffectTarget(1-self->player,self->id,0);
     return 0x7f;
    }
   }
  }
  return 0x7e;
 case 0x7f:
  Ov002_QueueShowTargetSlot((u8)gOv002_DuelRequestAndReply.value,(u8)(gOv002_DuelRequestAndReply.value>>8));
  self->targets[3] = Ov002_GetSlotCardId((u8)gOv002_DuelRequestAndReply.value,(u8)(gOv002_DuelRequestAndReply.value>>8));
  return 0x7e;
 case 0x7e:
  if (Ov002_CanSpecialSummon(self->player) && Ov002_CountFreeMonsterZones(self->player) && Ov002_IsTargetStillThere(self,0,0)) {
   int v = Ov002_GetTargetSlot(self,0);
   int a = (u8)v;
   int b = (u8)((u16)v >> 8);
   int id = Ov002_GetSlotCardId(a,b);
   if (*(u16 *)(gOv002_Duel_SlotActive+(a&1)*0x868+(short)b*0x14) && Card_IsMonster(id) && Card_CanSpecialSummonByEffect(id))
    self->targets[2] = Ov002_GetSlotCardId(a,b);
  }
  Ov002_BeginEventGroup();
  gOv002_Chain.side = 0;
  return 0x7d;
 case 0x7d:
  self->targets[1] = (&self->targets[2])[n];
  if (!self->targets[1]) return 0x64;
  self->targets[4] = Ov002_ListCards(player,self->id,self->targets[1]);
  gOv002_Chain.index = 0;
  if (!self->targets[4]) {
   Ov002_RequestCardPromptWithValue(player,self->id,0);
   return 0x78;
  }
  if (Ov002_CountFreeMonsterZones(player) >= self->targets[4]) return 0x7c;
  Ov002_RequestCardPromptWithValue(player,self->id,1);
  return 0x7a;
 case 0x7c:
  if (gOv002_Chain.index < self->targets[4]) {
   Ov002CardWord *p = &gOv002_CardListCards[gOv002_Chain.index];
   int mode = player!=self->player?2:0;
   Ov002_StartSpecialSummon(player,p,1,mode,0);
   gOv002_Chain.index++;
   return 0x7c;
  }
  return 0x78;
 case 0x7a:
  if (gOv002_Chain.index < self->targets[4]) {
   Ov002CardWord *p = &gOv002_CardListCards[gOv002_Chain.index];
   if ((u8)((u16)Ov002_FindCard(p->index*2+p->player)>>8)==11)
    Ov002_SendHandCardToGrave(player,p,0);
   gOv002_Chain.index++;
   return 0x7a;
  }
  Ov002_SendDeckCardsToGraveOrRemoveById(player,self->targets[1],1,player!=self->player?1:0);
  return 0x78;
 case 0x78:
  {
   int num = Ov002_CountOwnedOnFieldAndInGrave(player,self->targets[1]);
   if (num >= Card_GetDeckLimit(self->targets[1])) return 0x75;
   if (Card_IsSpecialSummonOnly(self->targets[1])) return 0x75;
   Ov002_QueueSetHandOpen(player,1);
   return 0x77;
  }
 case 0x77:
  Ov002_RequestShowOtherDeck(1-player);
  return 0x76;
 case 0x76:
  Ov002_QueueSetHandOpen(player,0);
  return 0x75;
 case 0x75:
  Ov002_QueueDeckShuffle(player);
  return 0x64;
 case 0x64:
  if (++gOv002_Chain.side < 2) return 0x7d;
  Ov002_EndEventGroup();
  return 0;
 }
 return 0;
}


