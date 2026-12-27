#include "game/ov002_choice_ids.h"

typedef unsigned short u16;
typedef unsigned char u8;
struct node { u16 kind; u16 owner:1; u16 rest:15; u16 pad4; u16 count; u16 arr8[5]; u16 f18; };
struct Node;
struct State { char pad[0x5a8]; int state; int slot; };
extern struct State data_ov002_022ce288;
extern u16 Ov002_GetTargetSlot(struct node *, int);
extern void Ov002_ShowPrompt(int player, int text);
extern int Ov002_CountInDeck(int self, int);
extern int Ov002_FindFreeSpellZone(int self);
extern int Ov002_HasSpellZoneForCard(int player, int);
extern void func_ov002_021d5d48(int, int, int);
extern void func_ov002_021e16a4(int player, int id, int all, int flag);
extern int Ov002_PlaceDeckCardById(int, int, int);
extern void Ov002_QueueDeckShuffle(int player);
extern int Ov002_MeetsEquipRules(struct node *self, int player, int idx);
extern int Ov002_UpdateDisabledSlotEffects(void);
extern int Ov002_IsTargetStillThere(struct Node *self, int idx, int *out);
extern void func_ov002_0226b054(int player);
int Ov002_ResolveEquipFromDeck(struct node *self) {
 int pair=Ov002_GetTargetSlot(self,0);
 switch(data_ov002_022ce288.state) {
 case 128:
  if (!Ov002_HasSpellZoneForCard(self->owner,0x13ea) || !Ov002_IsTargetStillThere((struct Node *)self,0,0) || !Ov002_MeetsEquipRules(self,(u8)pair,(u8)((u16)pair >> 8))) {
  if (Ov002_CountInDeck(self->owner,0x13ea)) {
   func_ov002_021e16a4(self->owner,0x13ea,0,0); return 1;
  } else { Ov002_ShowPrompt(self->owner,MSG_NO_DECK_TARGET); return 120; }
 } else { return 127; }
 case 127: {
  int slot=Ov002_FindFreeSpellZone(self->owner);
  data_ov002_022ce288.slot=slot;
  Ov002_PlaceDeckCardById(self->owner,0x13ea,slot);
  return 126;
 }
 case 126:
  func_ov002_021d5d48(self->owner, (u16)((u8)self->owner | ((u8)data_ov002_022ce288.slot << 8)), (u16)pair); return 125;
 case 125: Ov002_UpdateDisabledSlotEffects(); return 1;
 case 120: func_ov002_0226b054(1-self->owner); return 1;
 case 1: Ov002_QueueDeckShuffle(self->owner); return 0;
 default: return 0;
 }
}

