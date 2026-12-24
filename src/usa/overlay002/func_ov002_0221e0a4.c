#include "../game/ov002_duel.h"

struct Self {
 u16 id;
 u16 player:1; u16 idx:5; u16 pad2:10;
 u16 pad4:6; u16 value:9; u16 top4:1;
 u16 low6:8; u16 count:8;
 u16 entries[1];
};

extern void Ov002_QueueSetSlotCounter(int flag, int arg1, int arg2);
extern void Ov002_AddPlayerEffect(int player, int a, int b, int c);
int func_ov002_0221e0a4(struct Self *self) {
 int player = self->player;
 int idx = self->idx;
 Ov002CardWord *row = &data_ov002_022cf08c.players[player & 1].slots[idx].card;
 int mask, i;
 u16 packed;
 if (self->value != row->index * 2 + row->player) return 0;
 mask = 0;
 for (i = 0; i < self->count; i++) {
  u16 entry = self->entries[i];
  u8 hi = entry >> 8;
  u8 lo = entry & 0xff;
  if (self->id == 0x1aa9) lo = 1;
  mask |= 1 << (hi + (lo << 4));
 }
 Ov002_QueueSetSlotCounter(player, idx, mask);
 player = self->player;
 packed = (u8)player | ((u8)self->idx << 8);
 Ov002_AddPlayerEffect(player, packed, 6, 0);
 return 0;
}
