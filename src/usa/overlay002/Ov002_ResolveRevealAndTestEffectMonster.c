#include "../game/ov002_duel.h"

struct node { char pad[8]; u16 arr8[5]; u16 f18; };
struct Node;
struct State { char pad[0x5a8]; int mode; };
extern struct State data_ov002_022ce1a8;

extern u16 Ov002_GetTargetSlot(struct node *, int);
extern int Ov002_IsTargetStillThere(struct Node *self, int idx, int *out);
extern void Ov002_QueueFlipCardDisplay(int player, int slot, int faceUp);
extern void Ov002_QueueSendCardId(int player, int cardId);
extern void Ov002_QueueWait(int threshold);
extern int Card_IsEffectMonster(int id);
extern int Ov002_TryDestroyFirstTarget(void *self);
int Ov002_ResolveRevealAndTestEffectMonster(struct node *self) {
 int pair = Ov002_GetTargetSlot(self, 0);
 int player = (u8)pair;
 int slot = (u8)((u16)pair >> 8);
 int id = data_ov002_022cf08c.players[player & 1].slots[slot].card.id;
 switch (data_ov002_022ce1a8.mode) {
 case 0x80:
  if (Ov002_IsTargetStillThere((struct Node *)self, 0, 0) != 0 &&
      data_ov002_022cf08c.players[player & 1].slots[slot].active == 0 &&
      data_ov002_022cf08c.players[player & 1].slots[slot].value != 0) {
   Ov002_QueueFlipCardDisplay(player, slot, 1);
   return 0x7f;
  }
  return 0;
 case 0x7f:
  Ov002_QueueSendCardId(player, id);
  Ov002_QueueWait(0x1e);
  return 0x7e;
 case 0x7e:
  if (Card_IsEffectMonster(id) != 0) {
   if (Ov002_TryDestroyFirstTarget(self) != 0) return 0;
  }
  Ov002_QueueFlipCardDisplay(player, slot, 0);
  return 0;
 }
 return 0;
}
