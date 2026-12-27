#include "../game/ov002_duel.h"

struct Ov002Self { u16 f0, f2; u16 pad:2; u16 disabled:1; u16 rest:13; };
struct node;
struct Node;
struct State { char pad[0x5a8]; int action; };
extern struct State data_ov002_022ce1a8;

extern u16 Ov002_GetTargetSlot(struct node *, int);
extern int Ov002_IsTargetStillThere(struct Node *self, int idx, int *out);
extern void Ov002_FlipCardByEffect(struct Ov002Self *self, int, int, int);
extern void Ov002_QueueSetSlotFlag(int player, int slot, int bit, int enabled);
extern void Ov002_QueueSendCardId(int player, int cardId);
extern void Ov002_QueueWait(int threshold);
extern void Ov002_UpdatePumpking(int standbyPlayer, int skip);
extern int Ov002_GetSlotDefense(int, int);
extern int Ov002_TryDestroySlot(struct Ov002Self *self, int player, int idx);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
int Ov002_ResolveAcidTrapHole(struct Ov002Self *self) {
 int packed, player, row, id;
 if (self->disabled) return 0;
 packed = Ov002_GetTargetSlot((struct node *)self, 0);
 player = packed & 0xff;
 row = (int)(u16)packed >> 8;
 row = row & 0xff;
 id = data_ov002_022cf08c.players[player & 1].slots[(short)row].card.id;
 switch (data_ov002_022ce1a8.action) {
 case 0x80:
  if (Ov002_IsTargetStillThere((struct Node *)self, 0, 0) &&
      data_ov002_022cf08c.players[player & 1].slots[(short)row].value != 0 &&
      data_ov002_022cf08c.players[player & 1].slots[(short)row].active == 0) {
   func_ov002_021e2a4c();
   Ov002_FlipCardByEffect(self, player, row, 1);
   Ov002_QueueSetSlotFlag(player, row, 2, 1);
   return 0x7f;
  }
  return 0;
 case 0x7f:
  Ov002_QueueSendCardId(player, id);
  Ov002_QueueWait(30);
  Ov002_UpdatePumpking(-1, 0);
  return 0x7e;
 case 0x7e:
  if (Ov002_GetSlotDefense(player, row) > 2000) {
   Ov002_FlipCardByEffect(self, player, row, 0);
   Ov002_QueueSetSlotFlag(player, row, 2, 0);
  } else {
   Ov002_TryDestroySlot(self, player, row);
  }
  func_ov002_021e2b6c();
  return 1;
 }
 return 0;
}
