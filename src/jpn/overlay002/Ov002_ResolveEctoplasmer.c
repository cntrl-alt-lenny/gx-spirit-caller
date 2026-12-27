#include "../game/ov002_duel.h"

typedef struct { u16 f0; u16 flag0:1; u16 field:5; u16 :10; } Card021c1e44;
typedef struct Card {
 u16 id; u16 side:1; u16 unused2:13; u16 flipped:1; u16 unused3:1;
 u16 unused4:5; u16 active:1; u16 unused5:10; u16 pad[9];
 u16 effect; u16 owner:1; u16 unused6:15;
} Card;
extern char data_ov002_022ce1a8[];

extern int Card_GetAttack(int id);
extern int func_ov002_021c1d64(Card021c1e44 *a0, int a1, int a2);
extern int Ov002_TributeSlot(int a, int b, int c);
extern int Ov002_DealEffectDamage(Card *card, int side, int amount);
extern int Ov002_CountFittingSlots(void *effect);
extern void Ov002_RequestChooseEffectTarget(int player, int effectId, int value);
int Ov002_ResolveEctoplasmer(Card *self) {
 int player, slot, amount;
 int pair;
 switch (*(int *)(data_ov002_022ce1a8 + 0x5a8)) {
 case 0x80:
  if (Ov002_CountFittingSlots(self) == 0) return 0;
  Ov002_RequestChooseEffectTarget(data_ov002_022cf08c.turnPlayer, self->id, self->side);
  return 0x7f;
 case 0x7f:
  pair = data_ov002_022cf08c.replyValues[0];
  player = (u8)pair;
  slot = (u8)(pair >> 8);
  amount = Card_GetAttack(data_ov002_022cf08c.players[player & 1].slots[slot].card.id);
  if (func_ov002_021c1d64((Card021c1e44 *)self, player, slot) != 0) return 0;
  Ov002_TributeSlot((int)self, player, slot);
  Ov002_DealEffectDamage(self, 1 - data_ov002_022cf08c.turnPlayer, (amount + 1) >> 1);
  return 0;
 }
 return 0;
}
