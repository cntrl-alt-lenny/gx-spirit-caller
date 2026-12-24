#include "../game/ov002_duel.h"

typedef struct Card {
 u16 id;
 u16 side:1, slot:5, kind:6, pad2:2, flipped:1, pad3:1;
 u16 p4:2, blocked:1, p5:3, value:9, p6:1;
 u16 pad[3]; u16 count;
} Card;
struct Entry { u32 id:13, flag:1, pad:8, value:8, tail:2; int rest[4]; };
struct State { char pad[0x5a8]; int state; int index; };

extern struct State data_ov002_022ce1a8;
extern int Ov002_FindFreeSpellZone(int self);
extern int Ov002_ListCards(int ctx, int card_id, int arg2);
extern void func_ov002_021ae320(int a, int b);
extern void Ov002_OpenCardList(int player, int phase, int card, int arg);
extern int func_ov002_021afac0(void);
extern int *Ov002_GetChosenListCard(void);
extern void Ov002_QueueMoveCopyToSlot(int,int,int,int,int,int,int);
extern int Ov002_SlotHasEffectValue(int,int,int,int);
extern void Ov002_QueueShowCardEffect(int,int);
extern int Ov002_DealEffectDamage(Card *card,int side,int amount);
extern void Ov002_QueueDeckShuffle(int arg0);
extern int Ov002_PlaceDeckCardById(int,int,int);
extern void Ov002_QueueSetSlotCounter(int flag,int arg1,int arg2);
extern int Ov002_FindFaceUpSpellOrTrap(int arg0,int arg1);
extern int func_ov002_021e2fc4(int arg0,int arg1,int arg2);
extern void Ov002_QueueSetHandOpen(int self_thing,int arg1);
extern void func_ov002_0226af64(int arg0);
extern int func_ov002_02211a74(Card *self,int arg1);
int Ov002_ResolveTheFirstSarcophagus(Card *self, int arg1) {
 int side, slot, kind, card, dest;
 struct Entry *entry;
 if (self->blocked) return 0;
 if (self->kind == 5) {
  side = self->side;
  slot = self->slot;
  kind = data_ov002_022cf08c.players[side & 1].slots[slot].counter;
  card = 1;
  dest = Ov002_FindFreeSpellZone(side);
  if (self->value != data_ov002_022cf08c.players[self->side & 1].slots[self->slot].card.index * 2 + data_ov002_022cf08c.players[self->side & 1].slots[self->slot].card.player) return 0;
  switch (kind) { case 0: card = 0x17ae; break; case 1: card = 0x17ad; break; }
  switch (data_ov002_022ce1a8.state) {
  case 128:
   if (Ov002_ListCards(self->side,self->id,card) == 0) {
    func_ov002_021ae320(self->side,13); return 0;
   } else {
    func_ov002_021ae320(side,246); data_ov002_022ce1a8.index=1; return 127;
   }
  case 127:
   Ov002_OpenCardList(self->side,6,self->id,card); return 126;
  case 126:
   switch (func_ov002_021afac0()) {
   case 11:
    entry = (struct Entry *)Ov002_GetChosenListCard();
    slot = ((struct Entry *)Ov002_GetChosenListCard())->value * 2 + entry->flag;
    Ov002_QueueMoveCopyToSlot(side,11,slot,side,dest,1,0);
    if (Ov002_SlotHasEffectValue(side,11,0x1379,slot) != 0) {
     Ov002_QueueShowCardEffect(side,0x1379); Ov002_DealEffectDamage(self,side,2000);
    }
    if (data_ov002_022ce1a8.index != 0) Ov002_QueueDeckShuffle(side);
    break;
   case 13:
    Ov002_PlaceDeckCardById(side,(u16)card,dest); Ov002_QueueDeckShuffle(side); break;
   }
   return 120;
  case 120:
   if (kind < 2) Ov002_QueueSetSlotCounter(side,slot,kind+1);
   if (Ov002_FindFaceUpSpellOrTrap(side,0x17ae) >= 0 && Ov002_FindFaceUpSpellOrTrap(side,0x17ad) >= 0) {
    func_ov002_021e2fc4(((side << 31) & 0x80000000) | 0x200000 | ((slot << 16) & 0x1f0000) | self->id,(u16)(data_ov002_022cf08c.players[side & 1].slots[slot].card.index * 2 + data_ov002_022cf08c.players[side & 1].slots[slot].card.player),0);
   }
   return 0;
  case 110: Ov002_QueueSetHandOpen(side,1); return 109;
  case 109: func_ov002_0226af64(1-side); return 108;
  case 108: Ov002_QueueSetHandOpen(side,0); return 100;
  case 100: Ov002_QueueDeckShuffle(side); return 0;
  }
 } else if (self->count != 0) return func_ov002_02211a74(self,arg1);
 return 0;
}
