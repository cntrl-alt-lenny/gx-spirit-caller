#include "../game/ov002_duel.h"

struct node { char pad[8]; u16 arr8[5]; u16 f18; };
struct Node;
struct State { char pad[0x5a8]; int mode; };
extern struct State data_ov002_022ce1a8;

extern u16 Ov002_GetTargetSlot(struct node *, int);
extern int Ov002_IsTargetStillThere(struct Node *, int, int *);
extern void Ov002_QueueFlipCardDisplay(int, int, int);
extern void Ov002_QueueSendCardId(int, int);
extern void Ov002_QueueWait(int);
extern int Card_IsEffectMonster(int);
extern int func_ov002_0220e428(void *);
int func_ov002_0221d844(struct node *self) {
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
   if (func_ov002_0220e428(self) != 0) return 0;
  }
  Ov002_QueueFlipCardDisplay(player, slot, 0);
  return 0;
 }
 return 0;
}
