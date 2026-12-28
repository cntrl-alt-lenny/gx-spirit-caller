#include "../game/ov002_chain.h"

extern int Card_GetAttack(int id);
extern int Ov002_IsSlotUnaffectedByEffect(Ov002Effect *effect, int player, int slot);
extern int Ov002_TributeSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_DealEffectDamage(Ov002Effect *effect, int side, int amount);
extern int Ov002_CountFittingSlots(Ov002Effect *effect);
extern void Ov002_RequestChooseEffectTarget(int player, int effectId, int value);
int Ov002_ResolveEctoplasmer(Ov002Effect *self) {
 int player, slot, amount;
 int pair;
 switch (EFFECTS.resolveResult) {
 case 0x80:
  if (Ov002_CountFittingSlots(self) == 0) return 0;
  Ov002_RequestChooseEffectTarget(gOv002_Duel.turnPlayer, self->id, self->player);
  return 0x7f;
 case 0x7f:
  pair = gOv002_Duel.replyValues[0];
  player = (u8)pair;
  slot = (u8)(pair >> 8);
  amount = Card_GetAttack(gOv002_Duel.players[player & 1].slots[slot].card.id);
  if (Ov002_IsSlotUnaffectedByEffect(self, player, slot) != 0) return 0;
  Ov002_TributeSlot(self,player, slot);
  Ov002_DealEffectDamage(self, 1 - gOv002_Duel.turnPlayer, (amount + 1) >> 1);
  return 0;
 }
 return 0;
}
