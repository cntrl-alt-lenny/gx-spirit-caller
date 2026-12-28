#include "../game/ov002_effect.h"
typedef unsigned short u16;
extern int Ov002_GetEquippedSlot(int player, int slot);
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_CanTribute(int tributingPlayer, int player, int slot);
extern int Ov002_CountFreeMonsterZonesUncapped(int self);
extern int Ov002_IsZoneUsable(int player, int slot);
extern int Ov002_CanSpecialSummon(int player);
extern int Ov002_GetCardListArgument(Ov002Effect *self);
extern int Ov002_CountListableCards(int player, int card, int filter);
extern char gOv002_Duel_DeckCount[];
int Ov002_CanActivateTributeEquippedForSummon(Ov002Effect *self) {
 int slot;
 int side = self->player ^ self->swapPlayer;
 int row;
 slot = Ov002_GetEquippedSlot(self->player, self->slot);
 if (slot == 0xffff) return 0;
 if (!Ov002_SlotHasEffect(self->player, self->slot, self->id)) return 0;
 row = (unsigned char)(slot >> 8);
 slot = (unsigned char)slot;
 if (!Ov002_CanTribute(side, slot, row)) return 0;
 if (!Ov002_CountFreeMonsterZonesUncapped(side)) {
  if (slot != side || !Ov002_IsZoneUsable(slot, row)) return 0;
 }
 if (!Ov002_CanSpecialSummon(side)) return 0;
 if (*(int *)(gOv002_Duel_DeckCount + (self->player & 1) * 0x868) == 0) {
  int value = Ov002_GetCardListArgument(self);
  if (!Ov002_CountListableCards(self->player, self->id, value)) return 0;
 }
 return 1;
}
