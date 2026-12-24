#include "../game/ov002_duel.h"

struct Node0223def4 { char _pad[8]; u16 arr8[5]; u16 f18; };
struct Self {
 u16 f0;
 u16 player:1; u16 index:5; u16 :10;
 u16 :6; u16 serial:9; u16 :1;
 u16 :8; u16 count:8;
};

extern int Ov002_GetTargetCopy(struct Node0223def4 *self, int idx);
extern int Ov002_FindInGrave(int player, int id);
extern int Ov002_FindFreeSpellZone(int self);
extern void Ov002_QueueMoveCopyToSlot(int arg0, int arg1, int arg2, int arg3, int arg4, int arg5, int arg6);
extern void Ov002_QueueLinkSlots(int a, int b, int c, int d);
int func_ov002_02239ca4(struct Self *self) {
 Ov002CardWord *slot = &data_ov002_022cf08c.players[self->player & 1].slots[self->index].card;
 int id, found, dest;
 if (self->serial != slot->index * 2 + slot->player) return 0;
 if (data_ov002_022cf08c.players[self->player & 1].slots[self->index].active == 0) return 0;
 if (self->count != 0) {
  id = Ov002_GetTargetCopy((struct Node0223def4 *)self, 0);
  found = Ov002_FindInGrave(self->player, id);
  dest = Ov002_FindFreeSpellZone(self->player);
  if (dest < 0) return 0;
  if (found < 0) return 0;
  Ov002_QueueMoveCopyToSlot(self->player, 14, id, self->player, dest, 1, 0);
  Ov002_QueueLinkSlots(self->player, (u16)((u8)self->player | ((u8)dest << 8)), (u16)((u8)self->player | ((u8)self->index << 8)), 13);
 }
 return 0;
}
