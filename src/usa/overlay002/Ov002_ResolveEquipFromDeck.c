#include "game/ov002_choice_ids.h"
#include "../game/ov002_effect.h"

typedef unsigned char u8;
struct State { char pad[0x5a8]; int state; int slot; };
extern struct State gOv002_Chain;
extern u16 Ov002_GetTargetSlot(Ov002Effect *, int);
extern void Ov002_ShowPrompt(int player, int text);
extern int Ov002_CountInDeck(int player, int cardId);
extern int Ov002_FindFreeSpellZone(int self);
extern int Ov002_HasSpellZoneForCard(int player, int cardId);
extern void Ov002_QueueEquipLink(int player, int packedSource, int packedTarget);
extern void Ov002_SendDeckCardsToGraveOrRemoveById(int player, int id, int all, int flag);
extern int Ov002_PlaceDeckCardById(int player, int cardId, int slot);
extern void Ov002_QueueDeckShuffle(int player);
extern int Ov002_MeetsEquipRules(Ov002Effect *self, int player, int idx);
extern int Ov002_UpdateDisabledSlotEffects(void);
extern int Ov002_IsTargetStillThere(Ov002Effect *effect, int index, int *location);
extern void Ov002_RequestShowOtherDeck(int player);
int Ov002_ResolveEquipFromDeck(Ov002Effect *self) {
 int pair=Ov002_GetTargetSlot(self,0);
 switch(gOv002_Chain.state) {
 case 128:
  if (!Ov002_HasSpellZoneForCard(self->player,0x13ea) || !Ov002_IsTargetStillThere(self,0,0) || !Ov002_MeetsEquipRules(self,(u8)pair,(u8)((u16)pair >> 8))) {
  if (Ov002_CountInDeck(self->player,0x13ea)) {
   Ov002_SendDeckCardsToGraveOrRemoveById(self->player,0x13ea,0,0); return 1;
  } else { Ov002_ShowPrompt(self->player,MSG_NO_DECK_TARGET); return 120; }
 } else { return 127; }
 case 127: {
  int slot=Ov002_FindFreeSpellZone(self->player);
  gOv002_Chain.slot=slot;
  Ov002_PlaceDeckCardById(self->player,0x13ea,slot);
  return 126;
 }
 case 126:
  Ov002_QueueEquipLink(self->player, (u16)((u8)self->player | ((u8)gOv002_Chain.slot << 8)), (u16)pair); return 125;
 case 125: Ov002_UpdateDisabledSlotEffects(); return 1;
 case 120: Ov002_RequestShowOtherDeck(1-self->player); return 1;
 case 1: Ov002_QueueDeckShuffle(self->player); return 0;
 default: return 0;
 }
}
