#include "game/ov002_choice_ids.h"
#include "game/ov002_areas.h"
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
extern int Ov002_ListCards(int player, int card, int filter);
extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_OpenCardList(int player, int mode, int card, int filter);
extern int Ov002_GetChosenListArea(void);
extern int *Ov002_GetChosenListCard(void);
extern void Ov002_QueueMoveCopyToSlot(int sourcePlayer,int area,int copy,int targetPlayer,int slot,
        int faceUp,int battlePosition);
extern int Ov002_SlotHasEffectValue(int side,int slot,int effectId,int value);
extern void Ov002_QueueShowCardEffect(int player,int cardId);
extern int Ov002_DealEffectDamage(Card *card,int side,int amount);
extern void Ov002_QueueDeckShuffle(int player);
extern int Ov002_PlaceDeckCardById(int,int,int);
extern void Ov002_QueueSetSlotCounter(int player,int slot,int value);
extern int Ov002_FindFaceUpSpellOrTrap(int arg0,int arg1);
extern int Ov002_TryTriggerEffect(int trigger,int copy,int value);
extern void Ov002_QueueSetHandOpen(int player,int open);
extern void func_ov002_0226af64(int player);
extern int Ov002_ResolveSummonNamedListChoice(Card *effect,int previous);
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
    Ov002_ShowPrompt(self->side,MSG_NO_DECK_TARGET); return 0;
   } else {
    Ov002_ShowPrompt(side,246); data_ov002_022ce1a8.index=1; return 127;
   }
  case 127:
   Ov002_OpenCardList(self->side,LIST_CHOOSE_ONE,self->id,card); return 126;
  case 126:
   switch (Ov002_GetChosenListArea()) {
   case 11:
    entry = (struct Entry *)Ov002_GetChosenListCard();
    slot = ((struct Entry *)Ov002_GetChosenListCard())->value * 2 + entry->flag;
    Ov002_QueueMoveCopyToSlot(side,HAND,slot,side,dest,1,0);
    if (Ov002_SlotHasEffectValue(side,PLAYER_EFFECTS,0x1379,slot) != 0) {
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
    Ov002_TryTriggerEffect(((side << 31) & 0x80000000) | 0x200000 | ((slot << 16) & 0x1f0000) | self->id,(u16)(data_ov002_022cf08c.players[side & 1].slots[slot].card.index * 2 + data_ov002_022cf08c.players[side & 1].slots[slot].card.player),0);
   }
   return 0;
  case 110: Ov002_QueueSetHandOpen(side,1); return 109;
  case 109: func_ov002_0226af64(1-side); return 108;
  case 108: Ov002_QueueSetHandOpen(side,0); return 100;
  case 100: Ov002_QueueDeckShuffle(side); return 0;
  }
 } else if (self->count != 0) return Ov002_ResolveSummonNamedListChoice(self,arg1);
 return 0;
}
